#pragma once
#include <SFML/Graphics.hpp>
#include <string>
#include "aturan.h"
#include "meja.h"
#include "stik.h"
#include "pemain.h"

class Billiard {
public:
    Billiard();
    void jalan();

private:
    enum class Status { Menu, Aturan, Bermain, Jeda, KonfirmasiKeluar, Selesai };
    enum class ModeMain { DuaPemain, VsBot };

    sf::RenderWindow window;
    Meja meja;
    Stik stik;
    PemainManusia pemain;
    PemainManusia pemain2;
    PemainBot bot;
    Pemain* aktif = nullptr;
    Aturan aturan;
    ModeMain mode = ModeMain::DuaPemain;

    int tembakanManusia = 0;
    int bolaMasukManusia = 0;
    int pelanggaranManusia = 0;
    float tingkatBot = 0.5f;

    sf::Clock jam;
    Status status = Status::Menu;
    sf::Font font;
    bool adaFont = false;

    // Tombol menu
    sf::FloatRect tombolMulai;
    sf::FloatRect tombolVsBot;
    sf::FloatRect tombolLanjut;
    sf::FloatRect tombolKembali;

    //tombol jeda dan keluar
    sf::FloatRect tombolJeda, tombolLanjutkan, tombolKeluarJeda, tombolYa, tombolTidak;
    bool hoverJeda = false, hoverLanjutkan = false, hoverKeluarJeda = false, hoverYa = false, hoverTidak = false;

    //kelompok bola
    bool tembakanBerjalan = false;
    std::string notifTeks;
    float notifSisa = 0.f;

    //layar pemenang
    std::string pemenang;
    std::string alasanMenang;
    sf::FloatRect tombolMainLagi, tombolMenuSelesai;
    bool hoverMainLagi = false, hoverMenuSelesai = false;

    bool hoverTombol = false;
    bool hoverVsBot = false;
    bool hoverLanjut = false;
    bool hoverKembali = false;

    // Fungsi utama
    void prosesEvent();
    void update(float dt);
    void render();

    // Tampilan
    void renderMenu();
    void renderAturan();

    void renderJeda();
    void renderKonfirmasi();
    void renderSelesai();
    void bukaJeda();
    void lanjutDariJeda();
    void keluarKeMenu();
    void selesaiTembakan();
    void gantiGiliran();
    Pemain* pemainKedua();
    Pemain* lawanDari(Pemain* p);
    void perbaruiKesulitanBot(HasilGiliran hasil, int masukBaru);
    void gambarPanelKelompok();
    void gambarTombolJeda();
    void gambarNotif();
    void gambarStatus(); 

    void mulaiGame();
};

