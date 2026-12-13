#include "pemain.h"
#include "meja.h"
#include "bola.h"
#include <SFML/Graphics.hpp>
#include <algorithm>
#include <cmath>
#include "suara.h"

bool PemainManusia::ambilTembakan(const Meja& meja, const sf::RenderWindow& window, Tembakan& hasil) {
    const Bola* putih = nullptr;
    for (const auto& b : meja.daftarBola())
        if (b.jenis() == Jenis::putih) { putih = &b; break; }

    if (!putih || !putih->diMeja()) {
        menahan = false;
        kekuatan = 0.f;
        return false;
    }

    sf::Vector2f p = putih->posisi();
    sf::Vector2f m = window.mapPixelToCoords(sf::Mouse::getPosition(window));
    float sudut = std::atan2(m.y - p.y, m.x - p.x);

    bool tekan = sf::Mouse::isButtonPressed(sf::Mouse::Left);
    bool kanan = sf::Mouse::isButtonPressed(sf::Mouse::Right);

    // Klik kanan saat menahan klik kiri = batalkan tembakan.
    // Tombol kiri harus dilepas dulu sebelum bisa menarik lagi.
    if (kanan && menahan) {
        menahan = false;
        kekuatan = 0.f;
        bidik = { sudut, 0.f };
        perluLepas = true;
        Suara::klik();
    }

    if (!tekan) perluLepas = false;

    if (tekan && !perluLepas) {
        if (!menahan) {          
            menahan = true;
            kekuatan = 0.f;
            jamIsi.restart();
        }

        kekuatan = jamIsi.getElapsedTime().asSeconds() / 1.2f;
        if (kekuatan > 1.f) kekuatan = 1.f;

        bidik = { sudut, kekuatan }; 
        return false;                  
    }

    bidik = { sudut, 0.f };         

    if (menahan) {                    
        menahan = false;
        float k = kekuatan;
        kekuatan = 0.f;
        if (k > 0.03f) {             
            hasil = { sudut, k };
            return true;
        }
    }
    return false;
}

namespace {
sf::Vector2f kurang(sf::Vector2f a, sf::Vector2f b) {
    return {a.x - b.x, a.y - b.y};
}

float panjang(sf::Vector2f v) {
    return std::sqrt(v.x * v.x + v.y * v.y);
}

sf::Vector2f normal(sf::Vector2f v) {
    float p = panjang(v);
    if (p <= 0.0001f) return {1.f, 0.f};
    return {v.x / p, v.y / p};
}

float dot(sf::Vector2f a, sf::Vector2f b) {
    return a.x * b.x + a.y * b.y;
}

Kelompok kelompokDariJenis(Jenis j) {
    if (j == Jenis::polos) return Kelompok::polos;
    if (j == Jenis::strip) return Kelompok::strip;
    return Kelompok::belum;
}

bool jalurTerhalang(const Meja& meja, sf::Vector2f a, sf::Vector2f b,
                   const Bola* abaikan1, const Bola* abaikan2) {
    sf::Vector2f ab = kurang(b, a);
    float panjangAB = panjang(ab);
    if (panjangAB <= 0.0001f) return false;

    for (const auto& bola : meja.daftarBola()) {
        if (!bola.diMeja() || &bola == abaikan1 || &bola == abaikan2) continue;

        sf::Vector2f ap = kurang(bola.posisi(), a);
        float t = dot(ap, ab) / (panjangAB * panjangAB);
        if (t <= 0.f || t >= 1.f) continue;

        sf::Vector2f titik = {a.x + ab.x * t, a.y + ab.y * t};
        if (panjang(kurang(bola.posisi(), titik)) < bola.radius() * 2.f - 2.f)
            return true;
    }
    return false;
}

} 

Tembakan PemainBot::hitungTembakan(const Meja& meja) const {
    const Bola* putih = nullptr;
    for (const auto& b : meja.daftarBola())
        if (b.jenis() == Jenis::putih) { putih = &b; break; }

    if (!putih || !putih->diMeja()) return {0.f, 0.5f};

    int sisaKelompok = 0;
    int bolaObjek = 0;
    for (const auto& b : meja.daftarBola()) {
        if (!b.diMeja() || b.jenis() == Jenis::putih) continue;
        bolaObjek++;
        if (kelompok() != Kelompok::belum && kelompokDariJenis(b.jenis()) == kelompok())
            sisaKelompok++;
    }

    auto targetSah = [&](const Bola& b) {
        if (!b.diMeja() || b.jenis() == Jenis::putih) return false;
        if (kelompok() == Kelompok::belum) return b.jenis() != Jenis::hitam;
        if (sisaKelompok > 0) return kelompokDariJenis(b.jenis()) == kelompok();
        return b.jenis() == Jenis::hitam;
    };

    sf::FloatRect area = meja.areaMain();
    float skorTerbaik = 1e9f;
    Tembakan terbaik{0.f, 0.55f};
    bool adaRencana = false;

    std::uniform_real_distribution<float> acak01(0.f, 1.f);
    auto terapkanError = [&](Tembakan t) {
        float longgar = 1.f - tingkatKesulitan;
        float errMaks = 0.09f + (0.006f - 0.09f) * tingkatKesulitan;
        std::uniform_real_distribution<float> errSudut(-errMaks, errMaks);
        std::uniform_real_distribution<float> faktorDaya(1.f - longgar * 0.18f,
        1.f + longgar * 0.12f);
        t.sudut += errSudut(rng);
        t.kekuatan = std::max(0.25f, std::min(t.kekuatan * faktorDaya(rng), 0.95f));
        return t;
    };

    for (const auto& target : meja.daftarBola()) {
        if (!targetSah(target)) continue;

        for (const auto& lubang : meja.daftarLubang()) {
            sf::Vector2f keLubang = normal(kurang(lubang.posisi(), target.posisi()));
            sf::Vector2f titikKontak = {
                target.posisi().x - keLubang.x * (target.radius() + putih->radius()),
                target.posisi().y - keLubang.y * (target.radius() + putih->radius())
            };

            if (!area.contains(titikKontak)) continue;

            sf::Vector2f arahPukul = kurang(titikKontak, putih->posisi());
            float jarakPukul = panjang(arahPukul);
            if (jarakPukul < 1.f) continue;

            float cosSudut = dot(normal(arahPukul), keLubang);
            if (cosSudut < 0.15f) continue; // sudut potong terlalu tajam

            if (jalurTerhalang(meja, putih->posisi(), titikKontak, putih, &target)) continue;
            if (jalurTerhalang(meja, target.posisi(), lubang.posisi(), &target, putih)) continue;

            float jarakTarget = panjang(kurang(lubang.posisi(), target.posisi()));
            float skor = jarakPukul + jarakTarget + (1.f - cosSudut) * 450.f;
            // Bot lemah kadang memilih jalur yang bukan paling mudah.
            skor += acak01(rng) * (1.f - tingkatKesulitan) * 500.f;

            if (skor < skorTerbaik) {
                skorTerbaik = skor;
                float kekuatan = 0.45f + (jarakPukul + jarakTarget) / 1400.f;
                terbaik = Tembakan{std::atan2(arahPukul.y, arahPukul.x),
                   std::max(0.45f, std::min(kekuatan, 0.92f))};
                adaRencana = true;
            }
        }
    }

    if (adaRencana) return terapkanError(terbaik);

    const Bola* terdekat = nullptr;
    float jarakTerdekat = 1e9f;
    for (const auto& b : meja.daftarBola()) {
        if (!targetSah(b)) continue;
        float jarak = panjang(kurang(b.posisi(), putih->posisi()));
        if (jarak < jarakTerdekat) {
            jarakTerdekat = jarak;
            terdekat = &b;
        }
    }

    if (!terdekat) return {0.f, 0.5f};

    sf::Vector2f arah = kurang(terdekat->posisi(), putih->posisi());
    return terapkanError({std::atan2(arah.y, arah.x), bolaObjek >= 15 ? 0.9f : 0.55f});
}

bool PemainBot::ambilTembakan(const Meja& meja, const sf::RenderWindow&, Tembakan& hasil) {
    if (!rencanaSiap) {
        rencana = hitungTembakan(meja);
        bidik = rencana;
        rencanaSiap = true;
        jamTunggu.restart();
        return false;
    }

    bidik = rencana;

    if (jamTunggu.getElapsedTime().asSeconds() < 0.8f) return false;

    hasil = rencana;
    rencanaSiap = false;
    return true;
}
