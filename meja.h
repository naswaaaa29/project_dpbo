#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include "bola.h"
#include "lubang.h"

class Meja {
public:	
    Meja(sf::Vector2f posisi, sf::Vector2f ukuran);

    void susunBola();
    void update(float dt);
    void gambar(sf::RenderWindow& window) const;

    void setTema(int idx);
    int temaAktif() const { return indeksTema; }

    std::vector<Bola>&       daftarBola()       { return bola; }
    const std::vector<Bola>& daftarBola() const { return bola; }
    const std::vector<Lubang>& daftarLubang() const { return lubang; }
    Bola* bolaPutih();
    bool semuaBolaBerhenti() const;

    std::vector<int> ambilBolaMasuk();
    bool ambilBolaPutihMasuk();
    int ambilKontakPertama();

    sf::FloatRect areaMain() const;
    int sisaBola(Kelompok k) const;

private:
    sf::Vector2f pos;    
    sf::Vector2f ukuran;
    float tepi = 35.f;
    int indeksTema = 0;

    std::vector<Bola>   bola;
    std::vector<Lubang> lubang;
    std::vector<int>    masukTerakhir;
    bool putihMasukTerakhir = false;
    int kontakPertamaTerakhir = -1;    

    void buatLubang();
    void cekLubang();
    void cekTabrakanBola();
    sf::Vector2f posisiAwalPutih() const;
};
