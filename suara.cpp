#include "suara.h"

#include <SFML/Audio.hpp>

#include <algorithm>
#include <array>
#include <cmath>
#include <fstream>
#include <iostream>
#include <random>
#include <string>
#include <vector>

namespace {

const int MAKS_SUARA_SERENTAK = 16;
const int JUMLAH_EFEK = (int)Suara::Efek::JUMLAH;

struct Konfigurasi {
    const char* namaBerkas;
    float volumeDasar;
    float jedaMs;
    float pitchMin;
    float pitchMaks;
};

const Konfigurasi KONFIG[JUMLAH_EFEK] = {
    {"pukulan", 85.f,  40.f, 0.96f, 1.04f},
    {"tabrakan_bola", 70.f,  22.f, 0.90f, 1.12f},
    {"tabrakan_dinding", 50.f,  60.f, 0.92f, 1.10f},
    {"bola_masuk", 85.f,  60.f, 0.94f, 1.06f},
    {"bola_masuk_putih", 85.f,  60.f, 1.00f, 1.00f},
    {"pelanggaran", 75.f, 400.f, 1.00f, 1.00f},
    {"menang", 90.f, 600.f, 1.00f, 1.00f},
    {"kalah", 85.f, 600.f, 1.00f, 1.00f},
    {"klik", 55.f,  40.f, 1.00f, 1.00f},
    {"jeda", 65.f, 150.f, 1.00f, 1.00f},
};

struct BankSuara {
    sf::SoundBuffer buffer;
    bool siap = false;
};

struct Data {
    std::array<BankSuara, JUMLAH_EFEK> bank;
    std::array<sf::Sound, MAKS_SUARA_SERENTAK> kolam;
    std::array<float, JUMLAH_EFEK> terakhir;   // kapan terakhir diputar (ms)
    float volumeInduk = 80.f;
    bool  modeBisu = false;
    bool  sudahMuat = false;
    int   giliran = 0;

    Data() { terakhir.fill(-1000000.f); }
};

Data& data() {
    static Data d;
    return d;
}

float sekarangMs() {
    static sf::Clock jam;
    return jam.getElapsedTime().asMilliseconds();
}

float acak(float bawah, float atas) {
    if (atas <= bawah) return bawah;
    static std::mt19937 rng{std::random_device{}()};
    std::uniform_real_distribution<float> dist(bawah, atas);
    return dist(rng);
}

bool berkasAda(const std::string& jalur) {
    std::ifstream f(jalur.c_str(), std::ios::binary);
    return f.good();
}

sf::Sound* ambilSlot(Data& d) {
    for (auto& s : d.kolam)
        if (s.getStatus() == sf::Sound::Stopped) return &s;

    for (int i = 0; i < MAKS_SUARA_SERENTAK; ++i) {
        int idx = (d.giliran + i) % MAKS_SUARA_SERENTAK;
        if (d.kolam[idx].getStatus() != sf::Sound::Playing) return &d.kolam[idx];
    }
    return nullptr;
}

}

namespace Suara {

void muat(const std::string& folder) {
    Data& d = data();

    std::vector<std::string> tempat;
    auto tambah = [&tempat](const std::string& f) {
        if (f.empty()) return;
        if (std::find(tempat.begin(), tempat.end(), f) == tempat.end())
            tempat.push_back(f);
    };

    if (!folder.empty()) {
        std::string f = folder;
        if (f.back() != '/' && f.back() != '\\') f += '/';
        tambah(f);
    }
    tambah("");
    tambah("sfx/");
    tambah("assets/sfx/");
    tambah("assets/");
    tambah("audio/");
    tambah("sound/");

    static const char* ekstensi[] = {".wav", ".ogg", ".flac"};

    std::string tidakKetemu;
    int jumlahKurang = 0;

    for (int i = 0; i < JUMLAH_EFEK; ++i) {
        d.bank[i].siap = false;
        const std::string nama = KONFIG[i].namaBerkas;

        for (std::size_t t = 0; t < tempat.size() && !d.bank[i].siap; ++t) {
            for (std::size_t e = 0; e < 3 && !d.bank[i].siap; ++e) {
                const std::string jalur = tempat[t] + nama + ekstensi[e];
                if (!berkasAda(jalur)) continue;
                if (d.bank[i].buffer.loadFromFile(jalur))
                    d.bank[i].siap = true;
            }
        }

        if (!d.bank[i].siap) {
            jumlahKurang++;
            if (!tidakKetemu.empty()) tidakKetemu += ", ";
            tidakKetemu += nama;
        }
    }

    d.sudahMuat = true;

    if (jumlahKurang > 0) {
        std::cerr << "[Suara] " << jumlahKurang << " efek tidak ditemukan: "
                  << tidakKetemu << "\n"
                  << "[Suara] Taruh file .wav/.ogg di folder \"" << folder
                  << "\". Game tetap jalan tanpa suara.\n";
    }
}

void mainkan(Efek e, float skalaVolume) {
    const int i = (int)e;
    if (i < 0 || i >= JUMLAH_EFEK) return;

    Data& d = data();
    if (!d.sudahMuat) muat();

    if (!d.bank[i].siap || d.modeBisu) return;
    if (d.volumeInduk <= 0.f || skalaVolume <= 0.f) return;

    const Konfigurasi& k = KONFIG[i];
    const float sekarang = sekarangMs();

    //Agar ga bunyi terus-terusan untuk efek yang sama.
    if (sekarang - d.terakhir[i] < k.jedaMs) return;
    d.terakhir[i] = sekarang;

    sf::Sound* s = ambilSlot(d);
    if (!s) return;

    s->setBuffer(d.bank[i].buffer);
    s->setVolume(std::clamp(
        k.volumeDasar * (d.volumeInduk / 100.f) * skalaVolume, 0.f, 100.f));
    s->setPitch(acak(k.pitchMin, k.pitchMaks));
    s->play();

    d.giliran = (d.giliran + 1) % MAKS_SUARA_SERENTAK;
}

// ---------------- pemakaian khusus ----------------

void pukulan(float kekuatan) {
    const float k = std::clamp(kekuatan, 0.f, 1.f);
    mainkan(Efek::Pukulan, 0.45f + 0.55f * k);   // tembakan kuat = lebih nyaring
}

void tabrakanBola(float laju) {
    if (laju < 55.f) return;                     // sentuhan pelan tidak bunyi
    mainkan(Efek::TabrakanBola, std::clamp(laju / 650.f, 0.20f, 1.f));
}

void tabrakanDinding(float laju) {
    if (laju < 45.f) return;
    mainkan(Efek::TabrakanDinding, std::clamp(laju / 900.f, 0.15f, 1.f));
}

void bolaMasuk(bool putih) {
    mainkan(putih ? Efek::BolaPutihMasuk : Efek::BolaMasuk);
}

void klik()        { mainkan(Efek::Klik); }
void jeda()        { mainkan(Efek::Jeda); }
void pelanggaran() { mainkan(Efek::Pelanggaran); }
void menang()      { mainkan(Efek::Menang); }
void kalah()       { mainkan(Efek::Kalah); }

// ---------------- pengaturan umum ----------------

void setVolume(float volume) { data().volumeInduk = std::clamp(volume, 0.f, 100.f); }
float volume()               { return data().volumeInduk; }

void bisukan(bool b) {
    data().modeBisu = b;
    if (b) hentikanSemua();
}

bool bisu()        { return data().modeBisu; }
void alihkanBisu() { bisukan(!bisu()); }

void hentikanSemua() {
    for (auto& s : data().kolam) s.stop();
}

bool tersedia(Efek e) {
    Data& d = data();
    if (!d.sudahMuat) muat();
    const int i = (int)e;
    return i >= 0 && i < JUMLAH_EFEK && d.bank[i].siap;
}

}
