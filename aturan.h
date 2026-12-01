#pragma once
#include <string>
#include <vector>
#include "jenis.h"

class Bola;
class Meja;
class Pemain;

enum class HasilGiliran {
    LanjutMain,
    GantiGiliran,
    PelanggaranGantiGiliran,
    PenembakMenang,
    PenembakKalah
};

class Aturan {
    private:
        static Kelompok kelompokDari(Jenis j);
        static Jenis jenisDariNomor(int nomor);
        int sisaBolaKelompok(const Pemain& p, const Meja& meja) const;

        std::vector<Jenis> masukTembakanIni;   
        int kontakPertama = -1;               
        std::string alasan;                   

    public:
        void bolaMasuk(const Bola& b);

        void catatKontakPertama(int nomor);
        HasilGiliran evaluasi(Pemain& penembak, Pemain& lawan, const Meja& meja);

        const std::string& alasanTerakhir() const { return alasan; }

        void reset();
};
