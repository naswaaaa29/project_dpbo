#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include "bola.h"
#include "lubang.h"

class Meja {
public:	
    Meja(sf::Vector2f posisi, sf::Vector2f ukuran);

    void susunBola();
    void update(float dt);                 // minggu ke 3 (gerak/gesekan/tabrakan)
    void gambar(sf::RenderWindow& window) const;

    std::vector<Bola>&       daftarBola()       { return bola; }
    const std::vector<Bola>& daftarBola() const { return bola; }
    const std::vector<Lubang>& daftarLubang() const { return lubang; }
    Bola* bolaPutih();
    bool semuaBolaBerhenti() const; //true jika ga ada bola yang bergerak

    std::vector<int> ambilBolaMasuk();

    bool ambilBolaPutihMasuk();

    int ambilKontakPertama();

    sf::FloatRect areaMain() const;        // area hijau (dalam bantalan)
    
    int sisaBola(Kelompok k) const; // minggu 5

private:
    sf::Vector2f pos;    
    sf::Vector2f ukuran;     // ukuran luar meja
    float tepi = 35.f;       // tebal bingkai/bantalan

    std::vector<Bola>   bola;
    std::vector<Lubang> lubang;
    std::vector<int>    masukTerakhir; // nomor bola yang baru masuk lubang
    bool putihMasukTerakhir = false;
    int kontakPertamaTerakhir = -1;    

    void buatLubang();
    void cekLubang();
    void cekTabrakanBola();
    sf::Vector2f posisiAwalPutih() const;
};
