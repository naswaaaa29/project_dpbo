#include "stik.h"
#include "bola.h"
#include "meja.h"
#include "suara.h"
#include <algorithm>
#include <cmath>

namespace {
    float dot(sf::Vector2f a, sf::Vector2f b) {
        return a.x * b.x + a.y * b.y;
    }

    float panjang(sf::Vector2f v) {
        return std::sqrt(dot(v, v));
    }

    void gambarGarisPutus(sf::RenderWindow& window,
                          sf::Vector2f awal, sf::Vector2f akhir,
                          sf::Color warna) {
        sf::Vector2f delta = akhir - awal;
        float jarak = panjang(delta);
        if (jarak < 1.f) return;

        sf::Vector2f dir = delta / jarak;
        for (float d = 0.f; d <= jarak; d += 14.f) {
            sf::CircleShape dotShape(2.f);
            dotShape.setOrigin(2.f, 2.f);
            dotShape.setPosition(awal + dir * d);
            dotShape.setFillColor(warna);
            window.draw(dotShape);
        }
    }

    float jarakKeDinding(sf::Vector2f p, sf::Vector2f dir,
                         sf::FloatRect area, float r) {
        float t = 100000.f;

        if (dir.x > 0.0001f)
            t = std::min(t, (area.left + area.width - r - p.x) / dir.x);
        else if (dir.x < -0.0001f)
            t = std::min(t, (area.left + r - p.x) / dir.x);

        if (dir.y > 0.0001f)
            t = std::min(t, (area.top + area.height - r - p.y) / dir.y);
        else if (dir.y < -0.0001f)
            t = std::min(t, (area.top + r - p.y) / dir.y);

        return std::max(t, 0.f);
    }
}

void Stik::pukul(Bola& putih) {
    float laju = bidik.kekuatan * lajuMaks;
    sf::Vector2f v(std::cos(bidik.sudut) * laju,
                   std::sin(bidik.sudut) * laju);
    putih.setKecepatan(v);
    Suara::pukulan(bidik.kekuatan);
}

void Stik::gambar(sf::RenderWindow& window, const Bola& putih,
                  const Meja& meja) const {
    if (!putih.diMeja()) return;

    sf::Vector2f p = putih.posisi();
    float a = bidik.sudut;
    sf::Vector2f dir(std::cos(a), std::sin(a));
    float r = putih.radius();
    sf::FloatRect area = meja.areaMain();

    // Cari bola pertama yang akan kena bola putih
    const Bola* target = nullptr;
    float tBola = 100000.f;
    float diameter = 2.f * r;

    for (const auto& b : meja.daftarBola()) {
        if (!b.diMeja() || b.jenis() == Jenis::putih) continue;

        sf::Vector2f rel = b.posisi() - p;
        float proj = dot(rel, dir);
        if (proj <= 0.f) continue;

        float perp2 = dot(rel, rel) - proj * proj;
        if (perp2 > diameter * diameter) continue;

        float t = proj - std::sqrt(diameter * diameter - perp2);
        if (t >= 0.f && t < tBola) {
            tBola = t;
            target = &b;
        }
    }

    float tDinding = jarakKeDinding(p, dir, area, r);
    bool kenaBola = target != nullptr && tBola < tDinding;

    sf::Vector2f titikKontak = p + dir * (kenaBola ? tBola : tDinding);
    gambarGarisPutus(window, p + dir * r, titikKontak,
                     sf::Color(255, 255, 255, 170));

    if (kenaBola) {
        sf::CircleShape ghost(r);
        ghost.setOrigin(r, r);
        ghost.setPosition(titikKontak);
        ghost.setFillColor(sf::Color::Transparent);
        ghost.setOutlineThickness(1.5f);
        ghost.setOutlineColor(sf::Color(255, 255, 255, 180));
        window.draw(ghost);

        // Arah 2: arah bola target setelah kena bola putih.
        sf::Vector2f normal = target->posisi() - titikKontak;
        normal /= panjang(normal);

        float panjangArah2 = std::min(
            150.f, jarakKeDinding(target->posisi(), normal, area, r));

        gambarGarisPutus(window,
                         target->posisi() + normal * r,
                         target->posisi() + normal * panjangArah2,
                         sf::Color(255, 220, 90, 210));
    }

    float gap = r + 6.f + bidik.kekuatan * 60.f;
    float panjangStik = 170.f;
    sf::Vector2f belakang(-dir.x, -dir.y);
    sf::Vector2f pangkal = p + belakang * gap;
    float deg = a * 180.f / 3.14159265f + 180.f;

    sf::RectangleShape batang(sf::Vector2f(panjangStik, 6.f));
    batang.setOrigin(0.f, 3.f);
    batang.setPosition(pangkal);
    batang.setRotation(deg);
    const sf::Color warnaStik[4] = {
        sf::Color(190, 140, 70),   
        sf::Color(55, 62, 75),    
        sf::Color(165, 55, 65),    
        sf::Color(215, 175, 130)   
    };
    batang.setFillColor(warnaStik[indeksWarna]);
    window.draw(batang);

    sf::RectangleShape tip(sf::Vector2f(10.f, 6.f));
    tip.setOrigin(0.f, 3.f);
    tip.setPosition(pangkal);
    tip.setRotation(deg);
    tip.setFillColor(sf::Color(90, 120, 200));
    window.draw(tip);

    if (bidik.kekuatan > 0.f) {
        float w = 60.f, h = 7.f;
        sf::Vector2f barPos(p.x - w / 2.f, p.y - r - 20.f);

        sf::RectangleShape bg(sf::Vector2f(w, h));
        bg.setPosition(barPos);
        bg.setFillColor(sf::Color(0, 0, 0, 120));
        window.draw(bg);

        sf::RectangleShape isi(sf::Vector2f(w * bidik.kekuatan, h));
        isi.setPosition(barPos);
        sf::Uint8 merah = (sf::Uint8)(255 * bidik.kekuatan);
        sf::Uint8 hijau = (sf::Uint8)(255 * (1.f - bidik.kekuatan));
        isi.setFillColor(sf::Color(merah, hijau, 40));
        window.draw(isi);
    }
}
