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

// Berapa bunyi yang boleh berbunyi bersamaan (tabrakan bisa
// terjadi banyak sekaligus saat break).
const int MAKS_SUARA_SERENTAK = 16;
const int JUMLAH_EFEK = (int)Suara::Efek::JUMLAH;

struct Konfigurasi {
    const char* namaBerkas;  // tanpa ekstensi
    float volumeDasar;       // 0..100, sebelum dikali volume induk
    float jedaMs;            // jarak minimal antar bunyi yang sama
    float pitchMin;          // variasi nada supaya tidak monoton
    float pitchMaks;
};

// Urutan HARUS sama dengan enum Efek di suara.h
const Konfigurasi KONFIG[JUMLAH_EFEK] = {
    /* Pukulan         */ {"pukulan",          85.f,  40.f, 0.96f, 1.04f},
    /* TabrakanBola    */ {"tabrakan_bola",    70.f,  22.f, 0.90f, 1.12f},
    /* TabrakanDinding */ {"tabrakan_dinding", 50.f,  60.f, 0.92f, 1.10f},
    /* BolaMasuk       */ {"bola_masuk",       85.f,  60.f, 0.94f, 1.06f},
    /* BolaPutihMasuk  */ {"bola_masuk_putih", 85.f,  60.f, 1.00f, 1.00f},
    /* Pelanggaran     */ {"pelanggaran",      75.f, 400.f, 1.00f, 1.00f},
    /* Menang          */ {"menang",           90.f, 600.f, 1.00f, 1.00f},
    /* Kalah           */ {"kalah",            85.f, 600.f, 1.00f, 1.00f},
    /* Klik            */ {"klik",             55.f,  40.f, 1.00f, 1.00f},
    /* Jeda            */ {"jeda",             65.f, 150.f, 1.00f, 1.00f},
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

    // Backsound (musik latar).
    sf::Music musik;
    float volumeMusikInduk = 45.f;
    bool  musikSiap = false;
    bool  musikDijeda = false;

    Data() { terakhir.fill(-1000000.f); }
};

// Satu objek global, dibuat saat pertama dipakai.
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

// Sengaja cek file dulu supaya SFML tidak membanjiri konsol
// dengan pesan error untuk setiap path yang tidak ada.
bool berkasAda(const std::string& jalur) {
    std::ifstream f(jalur.c_str(), std::ios::binary);
    return f.good();
}

// Daftar folder yang dicari, urut dari yang paling spesifik.
std::vector<std::string> daftarTempat(const std::string& folder) {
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
    return tempat;
}

// Volume musik: 0 saat bisu, kalau tidak sesuai setelan Volume Musik.
void terapkanVolumeMusik(Data& d) {
    d.musik.setVolume(d.modeBisu ? 0.f : d.volumeMusikInduk);
}

// Ambil sf::Sound yang sedang bebas. Nullptr kalau semua sedang bunyi.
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
    const std::vector<std::string> tempat = daftarTempat(folder);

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

    // Jangan bunyi terus-terusan untuk efek yang sama.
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
    Data& d = data();
    d.modeBisu = b;
    if (b) hentikanSemua();
    terapkanVolumeMusik(d);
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

// ---------------- musik latar ----------------

void muatMusik(const std::string& folder) {
    Data& d = data();
    d.musikSiap = false;
    d.musikDijeda = false;

    static const char* nama[] = {"backsound", "musik"};
    // .mp3 hanya bisa diputar di SFML 2.6 ke atas. SFML 2.5 harus .ogg/.wav/.flac.
    static const char* ekstensi[] = {".mp3", ".ogg", ".wav", ".flac"};
    const std::vector<std::string> tempat = daftarTempat(folder);

    for (const char* n : nama) {
        for (const std::string& t : tempat) {
            for (const char* e : ekstensi) {
                const std::string jalur = t + n + e;
                if (!berkasAda(jalur)) continue;
                if (d.musik.openFromFile(jalur)) {
                    d.musikSiap = true;
                    break;
                }
            }
            if (d.musikSiap) break;
        }
        if (d.musikSiap) break;
    }

    if (!d.musikSiap) {
        std::cerr << "[Suara] Backsound tidak ditemukan. Taruh backsound.ogg atau "
                     "backsound.wav di folder \"" << folder << "\". "
                     "Game tetap jalan tanpa backsound.\n";
        return;
    }

    d.musik.setLoop(true);
    terapkanVolumeMusik(d);
}

void putarMusik() {
    Data& d = data();
    if (!d.musikSiap) return;
    d.musikDijeda = false;
    terapkanVolumeMusik(d);
    if (d.musik.getStatus() != sf::Music::Playing) d.musik.play();
}

void hentikanMusik() {
    Data& d = data();
    d.musikDijeda = false;
    d.musik.stop();
}

void jedakanMusik(bool jeda) {
    Data& d = data();
    if (!d.musikSiap) return;
    if (jeda) {
        d.musik.pause();
        d.musikDijeda = true;
    } else {
        d.musikDijeda = false;
        terapkanVolumeMusik(d);
        d.musik.play();
    }
}

void setVolumeMusik(float volume) {
    Data& d = data();
    d.volumeMusikInduk = std::clamp(volume, 0.f, 100.f);
    terapkanVolumeMusik(d);
}

float volumeMusik() { return data().volumeMusikInduk; }

bool musikTersedia() {
    Data& d = data();
    return d.musikSiap;
}

}
