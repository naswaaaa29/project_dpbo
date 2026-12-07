#ifndef SUARA_H
#define SUARA_H

#include <string>

namespace Suara {

enum class Efek {
    Pukulan,
    TabrakanBola,
    TabrakanDinding,
    BolaMasuk,
    BolaPutihMasuk,
    Pelanggaran,
    Menang,
    Kalah,
    Klik,
    Jeda,
    JUMLAH
};

void muat(const std::string& folder = "sfx");

void mainkan(Efek e, float skalaVolume = 1.f);

// Pemakaian khusus (atur volume sesuai keadaan):
void pukulan(float kekuatan);
void tabrakanBola(float laju);
void tabrakanDinding(float laju); 
void bolaMasuk(bool putih);
void klik();
void jeda();
void pelanggaran();
void menang();
void kalah();

// Pengaturan umum
void  setVolume(float volume);// volume induk 0..100
float volume();
void  bisukan(bool b);
bool  bisu();
void  alihkanBisu();// toggle (klik M)
void  hentikanSemua(); //stop semua bunyi yang sedang jalan

bool tersedia(Efek e); //false kalau file suaranya tidak ketemu
}

#endif
