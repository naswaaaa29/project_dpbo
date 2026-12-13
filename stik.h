#pragma once
#include <SFML/Graphics.hpp>
#include "jenis.h"

class Bola;
class Meja;

class Stik {
private:
    Tembakan bidik{0.f, 0.f};
    float lajuMaks = 1200.f; //kecepatan bola klo misalkan 100%
    int indeksWarna = 0;

public:
    void setWarna(int idx) {
        indeksWarna = ((idx % 4) + 4) % 4;
    }

    void aturBidik(const Tembakan& t) {
        bidik = t;
    } //nyimpen sudut sama kekuatan

    void pukul(Bola& putih);  // ngasih kecepatan ke bola putih

    void gambar(sf::RenderWindow& window, const Bola& putih, const Meja& meja) const;
};
