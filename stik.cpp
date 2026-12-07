#include "stik.h"
#include "bola.h"
#include <cmath>
#include "suara.h"

void Stik::pukul(Bola& putih) {
    float laju = bidik.kekuatan * lajuMaks;
    sf::Vector2f v(std::cos(bidik.sudut) * laju,
                   std::sin(bidik.sudut) * laju);
    putih.setKecepatan(v);
    Suara::pukulan(bidik.kekuatan);
}

void Stik::gambar(sf::RenderWindow& window, const Bola& putih) const {
    if (!putih.diMeja()) return;

    sf::Vector2f p = putih.posisi();
    float a = bidik.sudut;
    sf::Vector2f dir(std::cos(a), std::sin(a));
    float r = putih.radius();

    // Garis titik-titik bidikan (memudar perlahan seperti di mockup)
    const float panjangGaris = 230.f;
    const int   n = 16;
    for (int i = 1; i <= n; ++i) {
        float t0 = (float)i / n;
        sf::Vector2f titik = p + dir * (r + 6.f + t0 * panjangGaris);
        sf::Uint8 alpha = (sf::Uint8)(210 * (1.f - t0 * 0.65f));
        sf::CircleShape dot(2.f);
        dot.setOrigin(2.f, 2.f);
        dot.setPosition(titik);
        dot.setFillColor(sf::Color(255, 255, 255, alpha));
        window.draw(dot);
    }

    float gap         = r + 8.f + bidik.kekuatan * 65.f;
    float panjangStik = 210.f;
    sf::Vector2f belakang(-dir.x, -dir.y);
    sf::Vector2f pangkal = p + belakang * gap;
    float deg = a * 180.f / 3.14159265f + 180.f;

    // Bayangan stik di atas kain meja
    sf::RectangleShape bayanganStik(sf::Vector2f(panjangStik, 7.f));
    bayanganStik.setOrigin(0.f, 3.5f);
    bayanganStik.setPosition(pangkal.x + 3.f, pangkal.y + 5.f);
    bayanganStik.setRotation(deg);
    bayanganStik.setFillColor(sf::Color(0, 0, 0, 75));
    window.draw(bayanganStik);

    // Batang kayu utama (krem muda ke cokelat hangat)
    sf::RectangleShape batang(sf::Vector2f(panjangStik, 6.5f));
    batang.setOrigin(0.f, 3.25f);
    batang.setPosition(pangkal);
    batang.setRotation(deg);
    batang.setFillColor(sf::Color(214, 174, 114));
    window.draw(batang);

    // Pegangan belakang (butt) warna cokelat gelap
    sf::RectangleShape butt(sf::Vector2f(75.f, 7.5f));
    butt.setOrigin(-135.f, 3.75f);
    butt.setPosition(pangkal);
    butt.setRotation(deg);
    butt.setFillColor(sf::Color(82, 50, 28));
    window.draw(butt);

    // Ferrule putih (cincin di belakang tip seperti di gambar)
    sf::RectangleShape ferrule(sf::Vector2f(12.f, 6.f));
    ferrule.setOrigin(0.f, 3.f);
    ferrule.setPosition(pangkal);
    ferrule.setRotation(deg);
    ferrule.setFillColor(sf::Color(245, 245, 245));
    window.draw(ferrule);

    // Tip biru di ujung depan
    sf::RectangleShape tip(sf::Vector2f(4.f, 6.f));
    tip.setOrigin(0.f, 3.f);
    tip.setPosition(pangkal);
    tip.setRotation(deg);
    tip.setFillColor(sf::Color(70, 130, 210));
    window.draw(tip);

    // Power bar saat menarik stik
    if (bidik.kekuatan > 0.f) {
        float w = 64.f, h = 7.f;
        sf::Vector2f barPos(p.x - w / 2.f, p.y - r - 20.f);

        sf::RectangleShape bg(sf::Vector2f(w, h));
        bg.setPosition(barPos);
        bg.setFillColor(sf::Color(20, 22, 28, 180));
        window.draw(bg);

        sf::RectangleShape isi(sf::Vector2f(w * bidik.kekuatan, h));
        isi.setPosition(barPos);
        sf::Uint8 merah = (sf::Uint8)(255 * bidik.kekuatan);
        sf::Uint8 hijau = (sf::Uint8)(255 * (1.f - bidik.kekuatan));
        isi.setFillColor(sf::Color(merah, hijau, 60));
        window.draw(isi);
    }
}