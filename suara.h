#ifndef SUARA_H
#define SUARA_H

#include <string>

// ============================================================
//  suara.h  -  Pengelola efek suara (SFX) game billiard
//
//  Semua fungsi di sini bersifat global/statis, jadi cukup
//  #include "suara.h" di file .cpp yang butuh. Tidak ada
//  class baru di header lain, jadi billiard.h / bola.h / dst
//  TIDAK perlu diubah.
//
//  Kalau file audio belum ada, game tetap jalan normal
//  (hanya tanpa bunyi). Tidak akan crash.
// ============================================================

namespace Suara {

enum class Efek {
    Pukulan,           // stik mengenai bola putih
    TabrakanBola,      // dua bola saling bertabrakan
    TabrakanDinding,   // bola memantul di bantalan meja
    BolaMasuk,         // bola berwarna masuk lubang
    BolaPutihMasuk,    // bola putih masuk lubang
    Pelanggaran,       // foul / giliran pindah
    Menang,            // bola 8 masuk dengan sah
    Kalah,             // bola 8 masuk tapi melanggar
    Klik,              // tombol menu ditekan
    Jeda,              // buka / tutup menu jeda
    JUMLAH
};

// Muat semua file suara dari folder (default: "sfx").
// Ekstensi yang dicoba berurutan: .wav, .ogg, .flac
// Folder lain yang ikut dicari: "", "agents/sfx", "assets/", "audio/", "sound/".
// Aman dipanggil berkali-kali (memuat ulang).
void muat(const std::string& folder = "sfx");

// Putar efek. skalaVolume 1.f = volume normal, 0.5f = setengah.
// Otomatis memuat file kalau muat() belum dipanggil.
void mainkan(Efek e, float skalaVolume = 1.f);

// Pemakaian khusus (sudah mengatur volume sesuai keadaan):
void pukulan(float kekuatan);          // kekuatan tembakan 0..1
void tabrakanBola(float laju);         // laju relatif dalam px/detik
void tabrakanDinding(float laju);      // laju pantul dalam px/detik
void bolaMasuk(bool putih);
void klik();
void jeda();
void pelanggaran();
void menang();
void kalah();

// Pengaturan umum
void  setVolume(float volume);   // volume induk 0..100
float volume();
void  bisukan(bool b);
bool  bisu();
void  alihkanBisu();             // toggle (dipakai tombol M)
void  hentikanSemua();           // stop semua bunyi yang sedang jalan

bool tersedia(Efek e);           // false kalau file suaranya tidak ketemu

// ---------------- Backsound (musik latar) ----------------
// Dicari di folder yang sama seperti SFX: backsound.ogg / .wav / .flac,
// lalu musik.ogg / .wav. Aman dipanggil walau file belum ada.
void  muatMusik(const std::string& folder = "sfx");
void  putarMusik();              // mulai / lanjutkan, diulang terus
void  hentikanMusik();
void  jedakanMusik(bool jeda);   // pause saat menu jeda, lanjut lagi
void  setVolumeMusik(float volume);   // 0..100, terpisah dari SFX
float volumeMusik();
bool  musikTersedia();

}

#endif // SUARA_H
