#include "bola.h"
#include <cmath>
#include <string>
#include "suara.h"

Bola::Bola(int nomor, Jenis jenis, sf::Vector2f posisi)
    : nomorBola(nomor), jenisBola(jenis), pos(posisi) {}

sf::Color Bola::warnaDasar() const {
    switch (nomorBola % 8) {
        case 1:  return sf::Color(240, 200, 0);   // kuning
        case 2:  return sf::Color(0, 70, 200);    // biru
        case 3:  return sf::Color(210, 40, 40);   // merah
        case 4:  return sf::Color(120, 40, 160);  // ungu
        case 5:  return sf::Color(230, 120, 20);  // oranye
        case 6:  return sf::Color(20, 140, 70);   // hijau
        case 7:  return sf::Color(130, 30, 30);   // marun
        default: return sf::Color(240, 240, 240);
    }
}

void Bola::gerak(float dt) {
    // TODO minggu ke-4 : tabraan bola dengan dinding
    if (!aktif) return;
    
    //1. Mindahin bola sesuai kecepatan saat ini
    pos += vel * dt;

    //2. Laju berkurang setiap detik, arah geraknya ga berubah
    float laju = std::sqrt(vel.x * vel.x + vel.y * vel.y);
    if (laju == 0.f) return;

    float lajuBaru = laju - perlambatan * dt;
    if (lajuBaru < lajuBerhenti){
        vel = {0.f, 0.f};
    } else{
        vel = vel * (lajuBaru / laju); //bikin laju lebih kecil
    }
}

void Bola::cekDinding(sf::FloatRect batas) {
    if (!aktif) return;

    // dinding kiri
    if (pos.x - jari < batas.left) {
        pos.x = batas.left + jari;
        if (vel.x < 0.f) {
            Suara::tabrakanDinding(-vel.x);   // tambahan
            vel.x = -vel.x * restitusi;
        }
    }

    // dinding kanan
    if (pos.x + jari > batas.left + batas.width) {
        pos.x = batas.left + batas.width - jari;
        if (vel.x > 0.f){
            Suara::tabrakanDinding(vel.x);
            vel.x = -vel.x * restitusi;
        }
    }

    // dinding atas
    if (pos.y - jari < batas.top) {
        pos.y = batas.top + jari;
        if (vel.y < 0.f){
            Suara::tabrakanDinding(-vel.y);
            vel.y = -vel.y * restitusi;
        }
    }

    // dnding bawah
    if (pos.y + jari > batas.top + batas.height) {
        pos.y = batas.top + batas.height - jari;
        if (vel.y > 0.f){
            Suara::tabrakanDinding(vel.y);
            vel.y = -vel.y * restitusi;
        }
    }
}

bool Bola::tabrak(Bola& lain) {
    if (!aktif || !lain.aktif) return false;

    //Apakah kedua bola bersentuhan
    sf::Vector2f d = lain.pos - pos;
    float jarak = std::sqrt(d.x * d.x + d.y * d.y);
    float jarakMin = jari + lain.jari;
    if (jarak >= jarakMin) return false;

    //Arah tumbukan
    sf::Vector2f n(1.f, 0.f);
    if (jarak > 0.0001f) n = d * (1.f / jarak);

    //Pisahin bola yang saling tumpang tindih, masing-masing setengahnya
    float tumpang = jarakMin - jarak;
    pos -= n * (tumpang / 2.f);
    lain.pos += n * (tumpang / 2.f);

    //Seberapa cepat keduanya saling mendekat
    float vRel = (vel.x - lain.vel.x) * n.x + (vel.y - lain.vel.y) * n.y;
    if (vRel <= 0.f) return false;

    Suara::tabrakanBola(vRel);

    //Pertukaran kecepatan searah n
    float impuls = vRel * (1.f + restitusi) / 2.f;
    vel -= n * impuls;
    lain.vel += n * impuls;
    return true;
}

void Bola::gambar(sf::RenderWindow& window) const {
    if (!aktif) return;

    // 1. Bayangan bawah bola (drop shadow)
    sf::CircleShape bayangan(jari);
    bayangan.setOrigin(jari, jari);
    bayangan.setPosition(pos.x + 2.5f, pos.y + 3.5f);
    bayangan.setFillColor(sf::Color(0, 0, 0, 85));
    window.draw(bayangan);

    // 2. Badan bola
    sf::CircleShape c(jari);
    c.setOrigin(jari, jari);
    c.setPosition(pos);

    if (jenisBola == Jenis::putih) {
        c.setFillColor(sf::Color(242, 242, 242));
        window.draw(c);
    } else if (jenisBola == Jenis::hitam) {
        c.setFillColor(sf::Color(24, 26, 30));
        window.draw(c);
    } else if (jenisBola == Jenis::polos) {
        c.setFillColor(warnaDasar());
        window.draw(c);
    } else { // strip: bola putih dengan pita warna di tengah
        c.setFillColor(sf::Color(242, 242, 242));
        window.draw(c);

        sf::RectangleShape pita({1.75f * jari, jari});
        pita.setOrigin(0.875f * jari, jari / 2.f);
        pita.setPosition(pos);
        pita.setFillColor(warnaDasar());
        window.draw(pita);
    }

    // 3. Nomor bola (kecuali bola putih)
    if (jenisBola != Jenis::putih) {
        float rDalam = jari * 0.54f;
        sf::CircleShape lingkarNomor(rDalam);
        lingkarNomor.setOrigin(rDalam, rDalam);
        lingkarNomor.setPosition(pos);
        lingkarNomor.setFillColor(sf::Color(250, 250, 250));
        window.draw(lingkarNomor);

        static sf::Font font;
        static bool adaFont =
            font.loadFromFile("C:/Windows/Fonts/segoeuib.ttf") ||
            font.loadFromFile("C:/Windows/Fonts/arialbd.ttf")  ||
            font.loadFromFile("C:/Windows/Fonts/segoeui.ttf")  ||
            font.loadFromFile("C:/Windows/Fonts/arial.ttf");

        if (adaFont) {
            unsigned ukuran = (nomorBola >= 10) ? 8 : 9;
            sf::Text teks(std::to_string(nomorBola), font, ukuran);
            teks.setFillColor(sf::Color(15, 15, 15));

            sf::FloatRect b = teks.getLocalBounds();
            teks.setOrigin(b.left + b.width / 2.f, b.top + b.height / 2.f);
            teks.setPosition(pos);
            window.draw(teks);
        }
    }

    // 4. Kilau cahaya (specular highlight) agar bola terlihat 3D
    sf::CircleShape kilau(jari * 0.30f);
    kilau.setOrigin(jari * 0.30f, jari * 0.30f);
    kilau.setPosition(pos.x - jari * 0.32f, pos.y - jari * 0.34f);
    kilau.setFillColor(sf::Color(255, 255, 255, 75));
    window.draw(kilau);
}