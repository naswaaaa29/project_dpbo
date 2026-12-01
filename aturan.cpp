#include "aturan.h"
#include "pemain.h"
#include "meja.h"
#include "bola.h"

void Aturan::bolaMasuk(const Bola& b) {
    masukTembakanIni.push_back(b.jenis());
}

void Aturan::catatKontakPertama(int nomor) {
    if (kontakPertama == -1)
        kontakPertama = nomor;
}

void Aturan::reset() {
    masukTembakanIni.clear();
    kontakPertama = -1;
    alasan.clear();
}

Kelompok Aturan::kelompokDari(Jenis j) {
    if (j == Jenis::polos) return Kelompok::polos;
    if (j == Jenis::strip) return Kelompok::strip;
    return Kelompok::belum;
}

Jenis Aturan::jenisDariNomor(int nomor) {
    if (nomor == 0) return Jenis::putih;
    if (nomor == 8) return Jenis::hitam;
    if (nomor < 8)  return Jenis::polos;
    return Jenis::strip;
}

int Aturan::sisaBolaKelompok(const Pemain& p, const Meja& meja) const {
    int sisa = 0;
    for (const auto& b : meja.daftarBola()) {
        if (b.diMeja() && kelompokDari(b.jenis()) == p.kelompok() &&
            p.kelompok() != Kelompok::belum) {
            sisa++;
        }
    }
    return sisa;
}

HasilGiliran Aturan::evaluasi(Pemain& penembak, Pemain& lawan, const Meja& meja) {

    alasan.clear();
    Kelompok kelompokSebelum = penembak.kelompok();

    bool putihMasuk = false;
    bool hitamMasuk = false;
    for (Jenis j : masukTembakanIni) {
        if (j == Jenis::putih) putihMasuk = true;
        if (j == Jenis::hitam) hitamMasuk = true;
    }

    int masukSendiriSebelum = 0;
    if (kelompokSebelum != Kelompok::belum) {
        for (Jenis j : masukTembakanIni)
            if (kelompokDari(j) == kelompokSebelum)
                masukSendiriSebelum++;
    }
    int sisaSebelum = kelompokSebelum == Kelompok::belum
        ? 1
        : sisaBolaKelompok(penembak, meja) + masukSendiriSebelum;

    bool pelanggaran = false;
    if (putihMasuk) {
        pelanggaran = true;
        alasan = "Bola putih masuk lubang";
    } else if (kontakPertama == -1) {
        pelanggaran = true;
        alasan = "Bola putih tidak mengenai bola apa pun";
    } else {
        Jenis kena = jenisDariNomor(kontakPertama);
        if (kelompokSebelum == Kelompok::belum) {
            if (kena == Jenis::hitam) {
                pelanggaran = true;
                alasan = "Bola 8 kena duluan sebelum kelompok ditentukan";
            }
        } else if (sisaSebelum > 0) {
            if (kena == Jenis::hitam) {
                pelanggaran = true;
                alasan = "Bola 8 kena duluan sebelum kelompok habis";
            } else if (kelompokDari(kena) != kelompokSebelum) {
                pelanggaran = true;
                alasan = "Bola lawan kena duluan";
            }
        } else {
            if (kena != Jenis::hitam) {
                pelanggaran = true;
                alasan = "Setelah kelompok habis harus mengenai bola 8 duluan";
            }
        }
    }

    if (kelompokSebelum == Kelompok::belum && !pelanggaran) {
        for (Jenis j : masukTembakanIni) {
            Kelompok k = kelompokDari(j);
            if (k != Kelompok::belum) {
                penembak.setKelompok(k);
                lawan.setKelompok(k == Kelompok::polos ? Kelompok::strip
                                                        : Kelompok::polos);
                break;
            }
        }
    }

    int masukSendiri = 0;
    for (Jenis j : masukTembakanIni) {
        Kelompok k = kelompokDari(j);
        if (k == Kelompok::belum) continue;
        if (k == penembak.kelompok()) {
            penembak.tambahMasuk();
            masukSendiri++;
        } else if (k == lawan.kelompok()) {
            lawan.tambahMasuk();
        }
    }

    HasilGiliran hasil;
    if (hitamMasuk) {
        bool bolehMenang = kelompokSebelum != Kelompok::belum &&
                           sisaSebelum == 0 && !putihMasuk &&
                           kontakPertama == 8;
        if (bolehMenang) {
            alasan = "Bola 8 masuk dengan sah";
            hasil = HasilGiliran::PenembakMenang;
        } else {
            if (putihMasuk)
                alasan = "Bola 8 dan bola putih masuk bersamaan";
            else if (kelompokSebelum == Kelompok::belum || sisaSebelum > 0)
                alasan = "Bola 8 masuk sebelum kelompok habis";
            else if (alasan.empty())
                alasan = "Bola 8 masuk dengan pelanggaran";
            hasil = HasilGiliran::PenembakKalah;
        }
    } else if (pelanggaran) {
        hasil = HasilGiliran::PelanggaranGantiGiliran;
    } else if (masukSendiri > 0) {
        hasil = HasilGiliran::LanjutMain;
    } else {
        hasil = HasilGiliran::GantiGiliran;
    }

    masukTembakanIni.clear();
    kontakPertama = -1;
    return hasil;
}
