#include "billiard.h"
#include <algorithm>
#include <cmath>
#include <string>
#include <vector>
#include "suara.h"

static void teksTengah(sf::Text& t, float cx, float cy) {
    sf::FloatRect b = t.getLocalBounds();
    t.setOrigin(b.left + b.width / 2.f, b.top + b.height / 2.f);
    t.setPosition(cx, cy);
}

static void gambarRoundRect(sf::RenderWindow& w, sf::FloatRect r, float rad, sf::Color col) {
    rad = std::min(rad, std::min(r.width, r.height) / 2.f);
    sf::RectangleShape h({r.width - 2.f * rad, r.height});
    h.setPosition(r.left + rad, r.top);
    h.setFillColor(col);
    w.draw(h);

    sf::RectangleShape v({r.width, r.height - 2.f * rad});
    v.setPosition(r.left, r.top + rad);
    v.setFillColor(col);
    w.draw(v);

    for (int i = 0; i < 4; ++i) {
        sf::CircleShape c(rad);
        c.setFillColor(col);
        float cx = (i % 2 == 0) ? r.left + rad : r.left + r.width  - rad;
        float cy = (i < 2)      ? r.top  + rad : r.top  + r.height - rad;
        c.setPosition(cx - rad, cy - rad);
        w.draw(c);
    }
}

static void gambarBolaHias(sf::RenderWindow& w, const sf::Font& f, bool adaFont,
                           sf::Vector2f p, float r, sf::Color c, int nomor, bool strip = false) {
    sf::CircleShape sh(r);
    sh.setOrigin(r, r);
    sh.setPosition(p.x + 3.f, p.y + 5.f);
    sh.setFillColor(sf::Color(0, 0, 0, 95));
    w.draw(sh);

    sf::CircleShape b(r);
    b.setOrigin(r, r);
    b.setPosition(p);
    b.setFillColor(strip ? sf::Color(240, 240, 240) : c);
    w.draw(b);

    if (strip) {
        sf::RectangleShape pita({1.75f * r, r});
        pita.setOrigin(0.875f * r, r / 2.f);
        pita.setPosition(p);
        pita.setFillColor(c);
        w.draw(pita);
    }

    if (nomor > 0) {
        sf::CircleShape tengah(r * 0.48f);
        tengah.setOrigin(r * 0.48f, r * 0.48f);
        tengah.setPosition(p);
        tengah.setFillColor(sf::Color(248, 248, 248));
        w.draw(tengah);

        if (adaFont) {
            sf::Text txt(std::to_string(nomor), f, (unsigned)(r * 0.72f));
            txt.setFillColor(sf::Color(20, 22, 26));
            teksTengah(txt, p.x, p.y);
            w.draw(txt);
        }
    }

    sf::CircleShape hl(r * 0.28f);
    hl.setOrigin(r * 0.28f, r * 0.28f);
    hl.setPosition(p.x - r * 0.32f, p.y - r * 0.34f);
    hl.setFillColor(sf::Color(255, 255, 255, 70));
    w.draw(hl);
}

static const char* namaKelompok(Kelompok k){
    if (k == Kelompok::polos) return "POLOS";
    if (k == Kelompok::strip) return "STRIP";
    return "BELUM";
}

static void gambarIkonKelompok(sf::RenderWindow& w, sf::Vector2f p, float r, Kelompok k){
    sf::CircleShape c(r);
    c.setOrigin(r, r);
    c.setPosition(p);

    if (k == Kelompok::polos) {
        c.setFillColor(sf::Color(210, 40, 40));
        w.draw(c);
    } else if (k == Kelompok::strip) {
        c.setFillColor(sf::Color(245, 245, 245));
        w.draw(c);
        sf::RectangleShape pita({1.7f * r, r});
        pita.setOrigin(0.85f * r, r / 2.f);
        pita.setPosition(p);
        pita.setFillColor(sf::Color(210, 40, 40));
        w.draw(pita);
    } else {
        c.setFillColor(sf::Color(52, 56, 66));
        c.setOutlineThickness(2.f);
        c.setOutlineColor(sf::Color(95, 102, 115));
        w.draw(c);
    }
}

static void gambarIkonTombol(sf::RenderWindow& w, sf::Vector2f c, int jenis, sf::Color col) {
    if (jenis == 1) {
        sf::ConvexShape tri(3);
        tri.setPoint(0, {c.x - 5.f, c.y - 7.f});
        tri.setPoint(1, {c.x - 5.f, c.y + 7.f});
        tri.setPoint(2, {c.x + 7.f, c.y});
        tri.setFillColor(col);
        w.draw(tri);
    } else if (jenis == 2) {
        sf::RectangleShape kepala({16.f, 12.f});
        kepala.setOrigin(8.f, 6.f);
        kepala.setPosition(c.x, c.y + 1.f);
        kepala.setFillColor(sf::Color::Transparent);
        kepala.setOutlineThickness(1.8f);
        kepala.setOutlineColor(col);
        w.draw(kepala);

        sf::RectangleShape antena({2.f, 4.f});
        antena.setPosition(c.x - 1.f, c.y - 9.f);
        antena.setFillColor(col);
        w.draw(antena);

        for (float dx : {-3.5f, 3.5f}) {
            sf::CircleShape mata(1.5f);
            mata.setOrigin(1.5f, 1.5f);
            mata.setPosition(c.x + dx, c.y + 1.f);
            mata.setFillColor(col);
            w.draw(mata);
        }
    } else if (jenis == 3) {
        sf::RectangleShape garis({11.f, 2.f});
        garis.setOrigin(5.5f, 1.f);
        garis.setPosition(c.x + 1.f, c.y);
        garis.setFillColor(col);
        w.draw(garis);

        sf::ConvexShape ujung(3);
        ujung.setPoint(0, {c.x - 6.f, c.y});
        ujung.setPoint(1, {c.x - 1.f, c.y - 4.f});
        ujung.setPoint(2, {c.x - 1.f, c.y + 4.f});
        ujung.setFillColor(col);
        w.draw(ujung);
    } else if (jenis == 4) {
        sf::RectangleShape pintu({10.f, 14.f});
        pintu.setOrigin(5.f, 7.f);
        pintu.setPosition(c.x - 2.f, c.y);
        pintu.setFillColor(sf::Color::Transparent);
        pintu.setOutlineThickness(1.8f);
        pintu.setOutlineColor(col);
        w.draw(pintu);

        sf::RectangleShape panah({8.f, 2.f});
        panah.setPosition(c.x, c.y - 1.f);
        panah.setFillColor(col);
        w.draw(panah);
    }
}

static void gambarTombol(sf::RenderWindow& w, const sf::Font& f, bool adaFont,
                         sf::FloatRect r, const char* label, unsigned ukuran,
                         sf::Color normal, sf::Color sorot, bool hover,
                         int ikon = 0, sf::Color border = sf::Color::Transparent) {
    float rad = r.height / 2.f;
    if (border != sf::Color::Transparent) {
        gambarRoundRect(w, sf::FloatRect(r.left - 1.5f, r.top - 1.5f, r.width + 3.f, r.height + 3.f),
                        rad + 1.5f, border);
    }
    gambarRoundRect(w, r, rad, hover ? sorot : normal);

    if (adaFont) {
        sf::Text t(label, f, ukuran);
        t.setFillColor(sf::Color::White);
        float offsetIkon = (ikon > 0) ? 12.f : 0.f;
        teksTengah(t, r.left + r.width / 2.f + offsetIkon, r.top + r.height / 2.f);
        w.draw(t);

        if (ikon > 0) {
            sf::FloatRect tb = t.getGlobalBounds();
            gambarIkonTombol(w, {tb.left - 16.f, r.top + r.height / 2.f}, ikon, sf::Color::White);
        }
    }
}

// ---------------- Fitur Tambahan: Pengaturan, Nama Pemain & Combo Toast ----------------
namespace {

struct ComboToast {
    std::string pesan;
    sf::Color warna;
    sf::Vector2f pos;
    float sisaWaktu;
    float durasiTotal;
};

struct DataTambahan {
    // 1. Pengaturan, Tema Meja & Warna Stik (terpisah)
    bool buka = false;
    int pilihanKesulitan = 1;
    int pilihanTemaMeja = 0; // 0: Hijau, 1: Biru, 2: Maroon, 3: Ungu
    int pilihanTemaStik = 0; // 0: Kayu, 1: Carbon, 2: Merah, 3: Maple

    sf::FloatRect tombolMenu{380.f, 420.f, 240.f, 52.f};
    sf::FloatRect tombolSfxKurang{596.f, 138.f, 58.f, 38.f};
    sf::FloatRect tombolSfxTambah{666.f, 138.f, 58.f, 38.f};
    sf::FloatRect tombolMusikKurang{596.f, 186.f, 58.f, 38.f};
    sf::FloatRect tombolMusikTambah{666.f, 186.f, 58.f, 38.f};
    sf::FloatRect tombolSuara{596.f, 234.f, 128.f, 38.f};
    sf::FloatRect tombolMudah{500.f, 286.f, 96.f, 38.f};
    sf::FloatRect tombolSedang{604.f, 286.f, 96.f, 38.f};
    sf::FloatRect tombolSulit{708.f, 286.f, 96.f, 38.f};

    // Baris pilih warna MEJA (4 pilihan)
    sf::FloatRect tombolMeja[4] = {
        {460.f, 338.f, 82.f, 38.f},
        {548.f, 338.f, 82.f, 38.f},
        {636.f, 338.f, 82.f, 38.f},
        {724.f, 338.f, 82.f, 38.f}
    };

    // Baris pilih warna STIK (4 pilihan)
    sf::FloatRect tombolStik[4] = {
        {460.f, 390.f, 82.f, 38.f},
        {548.f, 390.f, 82.f, 38.f},
        {636.f, 390.f, 82.f, 38.f},
        {724.f, 390.f, 82.f, 38.f}
    };

    sf::FloatRect tombolKembali{420.f, 456.f, 160.f, 44.f};

    bool hMenu = false;
    bool hSfxKurang = false, hSfxTambah = false;
    bool hMusikKurang = false, hMusikTambah = false;
    bool hSuara = false, hMudah = false, hSedang = false, hSulit = false;
    bool hMeja[4] = {false, false, false, false};
    bool hStik[4] = {false, false, false, false};
    bool hKembali = false;

    // 2. Custom Nama Pemain 1 & 2
    std::string nama1 = "Pemain 1";
    std::string nama2 = "Pemain 2";
    int fokusInput = 0;
    sf::FloatRect kotakNama1{180.f, 392.f, 130.f, 34.f};
    sf::FloatRect kotakNama2{325.f, 392.f, 130.f, 34.f};

    // 3. Combo Toast & Streak
    std::vector<ComboToast> daftarToast;
    int streakP1 = 0;
    int streakP2 = 0;
};

DataTambahan extra;

void tambahToast(const std::string& teks, sf::Color warna, sf::Vector2f posisi = {500.f, 275.f}) {
    extra.daftarToast.push_back({teks, warna, posisi, 1.8f, 1.8f});
}

void updateToast(float dt) {
    for (auto& t : extra.daftarToast) {
        t.sisaWaktu -= dt;
        t.pos.y -= 32.f * dt;
    }
    extra.daftarToast.erase(
        std::remove_if(extra.daftarToast.begin(), extra.daftarToast.end(),
                       [](const ComboToast& t) { return t.sisaWaktu <= 0.f; }),
        extra.daftarToast.end()
    );
}

void gambarSemuaToast(sf::RenderWindow& window, const sf::Font& font, bool adaFont) {
    if (!adaFont) return;
    for (const auto& t : extra.daftarToast) {
        float rasio = std::max(0.f, std::min(1.f, t.sisaWaktu / (t.durasiTotal * 0.45f)));
        sf::Uint8 alpha = (sf::Uint8)(255 * rasio);

        sf::Text txt(t.pesan, font, 22);
        teksTengah(txt, t.pos.x, t.pos.y);

        sf::Text shadow = txt;
        shadow.setFillColor(sf::Color(12, 14, 18, (sf::Uint8)(210 * rasio)));
        shadow.move(2.f, 2.f);
        window.draw(shadow);

        txt.setFillColor(sf::Color(t.warna.r, t.warna.g, t.warna.b, alpha));
        window.draw(txt);
    }
}

float kesulitanAwalDari(int pilihan) {
    if (pilihan == 0) return 0.30f;
    if (pilihan == 2) return 0.75f;
    return 0.50f;
}

void lupakanHoverPengaturan() {
    extra.hSfxKurang = extra.hSfxTambah = false;
    extra.hMusikKurang = extra.hMusikTambah = false;
    extra.hSuara = false;
    extra.hMudah = extra.hSedang = extra.hSulit = false;
    for (int i = 0; i < 4; ++i) {
        extra.hMeja[i] = false;
        extra.hStik[i] = false;
    }
    extra.hKembali = false;
}

void prosesEventPengaturan(const sf::Event& event, Meja& meja, Stik& stik) {
    if (event.type == sf::Event::KeyPressed &&
        event.key.code == sf::Keyboard::Escape) {
        Suara::klik();
        extra.buka = false;
        lupakanHoverPengaturan();
        return;
    }

    if (event.type == sf::Event::MouseMoved) {
        sf::Vector2f m((float)event.mouseMove.x, (float)event.mouseMove.y);
        extra.hSfxKurang = extra.tombolSfxKurang.contains(m);
        extra.hSfxTambah = extra.tombolSfxTambah.contains(m);
        extra.hMusikKurang = extra.tombolMusikKurang.contains(m);
        extra.hMusikTambah = extra.tombolMusikTambah.contains(m);
        extra.hSuara = extra.tombolSuara.contains(m);
        extra.hMudah = extra.tombolMudah.contains(m);
        extra.hSedang = extra.tombolSedang.contains(m);
        extra.hSulit = extra.tombolSulit.contains(m);
        for (int i = 0; i < 4; ++i) {
            extra.hMeja[i] = extra.tombolMeja[i].contains(m);
            extra.hStik[i] = extra.tombolStik[i].contains(m);
        }
        extra.hKembali = extra.tombolKembali.contains(m);
        return;
    }

    if (event.type == sf::Event::MouseButtonReleased &&
        event.mouseButton.button == sf::Mouse::Left) {
        sf::Vector2f m((float)event.mouseButton.x, (float)event.mouseButton.y);

        if (extra.tombolSfxKurang.contains(m)) {
            Suara::setVolume(Suara::volume() - 10.f);
            Suara::klik();
        }
        else if (extra.tombolSfxTambah.contains(m)) {
            Suara::setVolume(Suara::volume() + 10.f);
            Suara::klik();
        }
        else if (extra.tombolMusikKurang.contains(m)) {
            Suara::setVolumeMusik(Suara::volumeMusik() - 10.f);
            Suara::klik();
        }
        else if (extra.tombolMusikTambah.contains(m)) {
            Suara::setVolumeMusik(Suara::volumeMusik() + 10.f);
            Suara::klik();
        }
        else if (extra.tombolSuara.contains(m)) {
            bool mauNyala = Suara::bisu();
            Suara::bisukan(!mauNyala);
            if (mauNyala) Suara::klik();
        }
        else if (extra.tombolMudah.contains(m)) {
            extra.pilihanKesulitan = 0;
            Suara::klik();
        }
        else if (extra.tombolSedang.contains(m)) {
            extra.pilihanKesulitan = 1;
            Suara::klik();
        }
        else if (extra.tombolSulit.contains(m)) {
            extra.pilihanKesulitan = 2;
            Suara::klik();
        }
        else if (extra.tombolKembali.contains(m)) {
            Suara::klik();
            extra.buka = false;
            lupakanHoverPengaturan();
        }
        else {
            for (int i = 0; i < 4; ++i) {
                if (extra.tombolMeja[i].contains(m)) {
                    extra.pilihanTemaMeja = i;
                    meja.setTema(i);
                    Suara::klik();
                    break;
                }
                if (extra.tombolStik[i].contains(m)) {
                    extra.pilihanTemaStik = i;
                    stik.setWarna(i);
                    Suara::klik();
                    break;
                }
            }
        }
    }
}

void gambarLayarPengaturan(sf::RenderWindow& window, const sf::Font& font, bool adaFont) {
    window.clear(sf::Color(20, 23, 28));

    sf::FloatRect kartu(180.f, 48.f, 640.f, 505.f);
    gambarRoundRect(window,
        sf::FloatRect(kartu.left - 1.5f, kartu.top - 1.5f, kartu.width + 3.f, kartu.height + 3.f),
        27.5f, sf::Color(55, 60, 72));
    gambarRoundRect(window, kartu, 26.f, sf::Color(28, 31, 38, 248));

    if (adaFont) {
        sf::Text judul("PENGATURAN", font, 30);
        judul.setFillColor(sf::Color(240, 242, 246));
        teksTengah(judul, 500.f, 90.f);
        window.draw(judul);
    }

    sf::RectangleShape garis({560.f, 1.5f});
    garis.setPosition(220.f, 122.f);
    garis.setFillColor(sf::Color(48, 53, 64));
    window.draw(garis);

    const sf::Color normal(44, 48, 58);
    const sf::Color sorot(62, 68, 80);
    const sf::Color hijau(82, 188, 122);
    const sf::Color hijauTerang(98, 210, 140);
    const sf::Color pinggir(75, 82, 95);
    const sf::Color angka(86, 198, 128);

    // 1. Volume SFX
    if (adaFont) {
        sf::Text label("Volume Efek (SFX)", font, 16);
        label.setFillColor(sf::Color(235, 238, 242));
        label.setPosition(220.f, 146.f);
        window.draw(label);

        sf::Text nilai(std::to_string((int)(Suara::volume() + 0.5f)) + "%", font, 16);
        nilai.setFillColor(angka);
        teksTengah(nilai, 566.f, 157.f);
        window.draw(nilai);
    }
    gambarTombol(window, font, adaFont, extra.tombolSfxKurang, "-", 20, normal, sorot, extra.hSfxKurang, 0, pinggir);
    gambarTombol(window, font, adaFont, extra.tombolSfxTambah, "+", 20, normal, sorot, extra.hSfxTambah, 0, pinggir);

    // 2. Volume Musik
    if (adaFont) {
        sf::Text label("Volume Musik", font, 16);
        label.setFillColor(sf::Color(235, 238, 242));
        label.setPosition(220.f, 194.f);
        window.draw(label);

        sf::Text nilai(std::to_string((int)(Suara::volumeMusik() + 0.5f)) + "%", font, 16);
        nilai.setFillColor(angka);
        teksTengah(nilai, 566.f, 205.f);
        window.draw(nilai);
    }
    gambarTombol(window, font, adaFont, extra.tombolMusikKurang, "-", 20, normal, sorot, extra.hMusikKurang, 0, pinggir);
    gambarTombol(window, font, adaFont, extra.tombolMusikTambah, "+", 20, normal, sorot, extra.hMusikTambah, 0, pinggir);

    // 3. Efek suara
    if (adaFont) {
        sf::Text label("Efek Suara", font, 16);
        label.setFillColor(sf::Color(235, 238, 242));
        label.setPosition(220.f, 242.f);
        window.draw(label);
    }
    bool nyala = !Suara::bisu();
    gambarTombol(window, font, adaFont, extra.tombolSuara, nyala ? "NYALA" : "BISU", 15,
                 nyala ? hijau : sf::Color(150, 60, 60),
                 nyala ? hijauTerang : sf::Color(175, 72, 72),
                 extra.hSuara, 0, pinggir);

    // 4. Kesulitan Bot
    if (adaFont) {
        sf::Text label("Kesulitan Awal Bot", font, 16);
        label.setFillColor(sf::Color(235, 238, 242));
        label.setPosition(220.f, 294.f);
        window.draw(label);
    }
    const char* namaTingkat[3] = { "MUDAH", "SEDANG", "SULIT" };
    const sf::FloatRect kotakTingkat[3] = { extra.tombolMudah, extra.tombolSedang, extra.tombolSulit };
    const bool hoverTingkat[3] = { extra.hMudah, extra.hSedang, extra.hSulit };
    for (int i = 0; i < 3; ++i) {
        bool dipilih = (extra.pilihanKesulitan == i);
        gambarTombol(window, font, adaFont, kotakTingkat[i], namaTingkat[i], 13,
                     dipilih ? hijau : normal,
                     dipilih ? hijauTerang : sorot,
                     hoverTingkat[i], 0, pinggir);
    }

    // 5. Warna Kain Meja (bebas pilih sendiri)
    if (adaFont) {
        sf::Text label("Warna Meja", font, 16);
        label.setFillColor(sf::Color(235, 238, 242));
        label.setPosition(220.f, 346.f);
        window.draw(label);
    }
    const char* namaMeja[4] = { "HIJAU", "BIRU", "MAROON", "UNGU" };
    const sf::Color aksenMeja[4] = {
        sf::Color(44, 145, 82),
        sf::Color(35, 110, 190),
        sf::Color(165, 45, 65),
        sf::Color(115, 65, 150)
    };
    for (int i = 0; i < 4; ++i) {
        bool dipilih = (extra.pilihanTemaMeja == i);
        gambarTombol(window, font, adaFont, extra.tombolMeja[i], namaMeja[i], 12,
                     dipilih ? aksenMeja[i] : normal,
                     aksenMeja[i],
                     extra.hMeja[i], 0, dipilih ? sf::Color::White : pinggir);
    }

    // 6. Warna Stik Biliar (bebas pilih terpisah dari meja)
    if (adaFont) {
        sf::Text label("Warna Stik", font, 16);
        label.setFillColor(sf::Color(235, 238, 242));
        label.setPosition(220.f, 398.f);
        window.draw(label);
    }
    const char* namaStik[4] = { "KAYU", "CARBON", "MERAH", "MAPLE" };
    const sf::Color aksenStik[4] = {
        sf::Color(175, 125, 60),
        sf::Color(65, 72, 86),
        sf::Color(165, 55, 65),
        sf::Color(195, 155, 110)
    };
    for (int i = 0; i < 4; ++i) {
        bool dipilih = (extra.pilihanTemaStik == i);
        gambarTombol(window, font, adaFont, extra.tombolStik[i], namaStik[i], 12,
                     dipilih ? aksenStik[i] : normal,
                     aksenStik[i],
                     extra.hStik[i], 0, dipilih ? sf::Color::White : pinggir);
    }

    gambarTombol(window, font, adaFont, extra.tombolKembali, "KEMBALI", 15,
                 normal, sorot, extra.hKembali, 3, pinggir);

    if (adaFont) {
        sf::Text hint("Tekan ESC untuk kembali", font, 12);
        hint.setFillColor(sf::Color(145, 152, 165));
        teksTengah(hint, 500.f, 522.f);
        window.draw(hint);
    }

    window.display();
}

} // namespace

Billiard::Billiard()
    : window(sf::VideoMode(1000, 600), "Billiard - Kelompok 01"),
      meja({50.f, 75.f}, {900.f, 450.f}),
      pemain("Pemain 1"), pemain2("Pemain 2"), bot("Bot") {
    window.setFramerateLimit(60);
    meja.susunBola();

    tombolMulai = sf::FloatRect(380.f, 292.f, 240.f, 52.f);
    tombolVsBot = sf::FloatRect(380.f, 356.f, 240.f, 52.f);
    tombolKembali = sf::FloatRect(300.f, 465.f, 175.f, 46.f);
    tombolLanjut = sf::FloatRect(500.f, 465.f, 200.f, 46.f);
    
    tombolJeda = sf::FloatRect(912.f, 16.f, 44.f, 40.f);
    tombolLanjutkan = sf::FloatRect(350.f, 245.f, 300.f, 56.f);
    tombolKeluarJeda = sf::FloatRect(350.f, 325.f, 300.f, 56.f);
    tombolYa = sf::FloatRect(320.f, 320.f, 170.f, 52.f);
    tombolTidak = sf::FloatRect(510.f, 320.f, 170.f, 52.f);
    tombolMenuSelesai = sf::FloatRect(320.f, 365.f, 170.f, 52.f);
    tombolMainLagi = sf::FloatRect(510.f, 365.f, 170.f, 52.f);

    aktif = &pemain;
    
    adaFont =
        font.loadFromFile("C:/Windows/Fonts/segoeuib.ttf") ||
        font.loadFromFile("C:/Windows/Fonts/arialbd.ttf")  ||
        font.loadFromFile("C:/Windows/Fonts/segoeui.ttf")  ||
        font.loadFromFile("C:/Windows/Fonts/arial.ttf");
    
    Suara::muat("sfx");
    Suara::setVolume(80.f);

    Suara::muatMusik("sfx");
    Suara::setVolumeMusik(45.f);
    Suara::putarMusik();
}

void Billiard::jalan() {
    while (window.isOpen()) {
        float dt = jam.restart().asSeconds();
        if (dt > 0.05f) dt = 0.05f;
        prosesEvent();
        update(dt);
        render();
    }
}

void Billiard::prosesEvent() {
    sf::Event event;
    while (window.pollEvent(event)) {

        if (event.type == sf::Event::Closed) {
            window.close();
            continue;
        }

        // Shortcut M untuk mute (jangan aktif saat sedang mengetik nama di layar Aturan!)
        bool sedangKetikNama = (status == Status::Aturan && mode == ModeMain::DuaPemain && extra.fokusInput != 0);
        if (!sedangKetikNama && event.type == sf::Event::KeyPressed &&
            event.key.code == sf::Keyboard::M) {
            Suara::alihkanBisu();
            continue;
        }

        if (status == Status::Menu) {
            if (extra.buka) {
                prosesEventPengaturan(event, meja, stik);
                continue;
            }

            if (event.type == sf::Event::MouseMoved) {
                sf::Vector2f m((float)event.mouseMove.x, (float)event.mouseMove.y);
                hoverTombol = tombolMulai.contains(m);
                hoverVsBot = tombolVsBot.contains(m);
                extra.hMenu = extra.tombolMenu.contains(m);
            }

            else if (event.type == sf::Event::MouseButtonReleased &&
                     event.mouseButton.button == sf::Mouse::Left) {
                sf::Vector2f m((float)event.mouseButton.x, (float)event.mouseButton.y);

                if (tombolMulai.contains(m)) {
                    Suara::klik();
                    mode = ModeMain::DuaPemain;
                    extra.fokusInput = 1;
                    status = Status::Aturan;
                }
                else if (tombolVsBot.contains(m)) {
                    Suara::klik();
                    mode = ModeMain::VsBot;
                    extra.fokusInput = 0;
                    status = Status::Aturan;
                }
                else if (extra.tombolMenu.contains(m)) {
                    Suara::klik();
                    extra.buka = true;
                    lupakanHoverPengaturan();
                }
            }

            else if (event.type == sf::Event::KeyPressed &&
                     (event.key.code == sf::Keyboard::Return ||
                      event.key.code == sf::Keyboard::Space)) {
                mode = ModeMain::DuaPemain;
                extra.fokusInput = 1;
                status = Status::Aturan;
            }
        }

        else if (status == Status::Aturan) {
            if (event.type == sf::Event::MouseMoved) {
                sf::Vector2f m((float)event.mouseMove.x, (float)event.mouseMove.y);
                hoverLanjut = tombolLanjut.contains(m);
                hoverKembali = tombolKembali.contains(m);
            }

            else if (event.type == sf::Event::MouseButtonReleased &&
                     event.mouseButton.button == sf::Mouse::Left) {
                sf::Vector2f m((float)event.mouseButton.x, (float)event.mouseButton.y);

                if (mode == ModeMain::DuaPemain && extra.kotakNama1.contains(m)) {
                    Suara::klik();
                    extra.fokusInput = 1;
                }
                else if (mode == ModeMain::DuaPemain && extra.kotakNama2.contains(m)) {
                    Suara::klik();
                    extra.fokusInput = 2;
                }
                else if (tombolKembali.contains(m)) {
                    Suara::klik();
                    extra.fokusInput = 0;
                    status = Status::Menu;
                }
                else if (tombolLanjut.contains(m)) {
                    Suara::klik();
                    extra.fokusInput = 0;
                    mulaiGame();
                }
                else {
                    extra.fokusInput = 0;
                }
            }

            // Input keyboard untuk mengganti nama Pemain 1 & Pemain 2
            else if (mode == ModeMain::DuaPemain && extra.fokusInput != 0 &&
                     event.type == sf::Event::TextEntered) {
                std::string& targetNama = (extra.fokusInput == 1) ? extra.nama1 : extra.nama2;
                sf::Uint32 ch = event.text.unicode;

                if (ch == 8) { // Backspace
                    if (!targetNama.empty()) targetNama.pop_back();
                }
                else if (ch == 9 || ch == 13) { // Tab atau Enter -> pindah kotak / mulai
                    if (extra.fokusInput == 1) extra.fokusInput = 2;
                    else {
                        extra.fokusInput = 0;
                        mulaiGame();
                    }
                }
                else if (ch >= 32 && ch < 127 && targetNama.size() < 12) {
                    targetNama += static_cast<char>(ch);
                }
            }
        }
    
        else if (status == Status::Bermain) {
            if (event.type == sf::Event::KeyPressed) {
                if (event.key.code == sf::Keyboard::Escape) {
                    bukaJeda();
                }
            }

            else if (event.type == sf::Event::MouseMoved) {
                sf::Vector2f m((float)event.mouseMove.x, (float)event.mouseMove.y);
                hoverJeda = tombolJeda.contains(m);
            }

            else if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left) {
                sf::Vector2f m((float)event.mouseButton.x, (float)event.mouseButton.y);
                if (tombolJeda.contains(m)) bukaJeda();
            }
        }

        else if (status == Status::Jeda) {
            if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Escape) {
                lanjutDariJeda();
            }
            else if (event.type == sf::Event::MouseMoved) {
                sf::Vector2f m((float)event.mouseMove.x, (float)event.mouseMove.y);
                hoverLanjutkan  = tombolLanjutkan.contains(m);
                hoverKeluarJeda = tombolKeluarJeda.contains(m);
            }
            else if (event.type == sf::Event::MouseButtonReleased && event.mouseButton.button == sf::Mouse::Left) {
                sf::Vector2f m((float)event.mouseButton.x, (float)event.mouseButton.y);
                if (tombolLanjutkan.contains(m)) {
                    lanjutDariJeda();
                }
                else if (tombolKeluarJeda.contains(m)) {
                    Suara::klik();
                    hoverYa = hoverTidak = false;
                    status = Status::KonfirmasiKeluar;
                }
            }
        }

        else if (status == Status::KonfirmasiKeluar) {
            if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Escape) {
                status = Status::Jeda;
            }
            else if (event.type == sf::Event::MouseMoved) {
                sf::Vector2f m((float)event.mouseMove.x, (float)event.mouseMove.y);
                hoverYa = tombolYa.contains(m);
                hoverTidak = tombolTidak.contains(m);
            }
            else if (event.type == sf::Event::MouseButtonReleased && event.mouseButton.button == sf::Mouse::Left) {
                sf::Vector2f m((float)event.mouseButton.x, (float)event.mouseButton.y);
                if (tombolYa.contains(m)) {
                    Suara::klik();
                    keluarKeMenu();
                }
                else if (tombolTidak.contains(m)) {
                    Suara::klik();
                    status = Status::Jeda;
                }
            }
        }

        else if (status == Status::Selesai) {
            if (event.type == sf::Event::KeyPressed &&
                (event.key.code == sf::Keyboard::Return ||
                 event.key.code == sf::Keyboard::Space)) {
                mulaiGame();
            }
            else if (event.type == sf::Event::KeyPressed &&
                     event.key.code == sf::Keyboard::Escape) {
                keluarKeMenu();
            }
            else if (event.type == sf::Event::MouseMoved) {
                sf::Vector2f m((float)event.mouseMove.x, (float)event.mouseMove.y);
                hoverMainLagi = tombolMainLagi.contains(m);
                hoverMenuSelesai = tombolMenuSelesai.contains(m);
            }
            else if (event.type == sf::Event::MouseButtonReleased &&
                     event.mouseButton.button == sf::Mouse::Left) {
                sf::Vector2f m((float)event.mouseButton.x, (float)event.mouseButton.y);
                if (tombolMainLagi.contains(m)) {
                    Suara::klik();
                    mulaiGame();
                }
                else if (tombolMenuSelesai.contains(m)) {
                    Suara::klik();
                    keluarKeMenu();
                }
            }
        }
    }
}

Pemain* Billiard::pemainKedua() {
    return mode == ModeMain::VsBot ? static_cast<Pemain*>(&bot)
        : static_cast<Pemain*>(&pemain2);
}

Pemain* Billiard::lawanDari(Pemain* p) {
    return p == &pemain ? pemainKedua() : &pemain;
}

void Billiard::perbaruiKesulitanBot(HasilGiliran hasil, int masukBaru) {
    if (mode != ModeMain::VsBot) return;

    tembakanManusia++;
    bolaMasukManusia += std::max(0, masukBaru);
    if (hasil == HasilGiliran::PelanggaranGantiGiliran) pelanggaranManusia++;

    float rasioMasuk = std::max(0.f, std::min((float)bolaMasukManusia / tembakanManusia, 1.f));
    float rasioPelanggaran = (float)pelanggaranManusia / tembakanManusia;
    
    float targetTingkat = std::max(0.05f, std::min(0.15f + 0.75f * rasioMasuk - 0.25f * rasioPelanggaran, 1.f));
    tingkatBot += std::max(-0.10f, std::min(targetTingkat - tingkatBot, 0.10f));
    tingkatBot = std::max(0.05f, std::min(tingkatBot, 1.f));
    bot.setTingkatKesulitan(tingkatBot);
}

void Billiard::mulaiGame() {
    meja.susunBola();
    meja.setTema(extra.pilihanTemaMeja);
    stik.setWarna(extra.pilihanTemaStik);

    pemain.reset();
    pemain2.reset();
    bot.reset();

    // Terapkan nama custom jika mode 2 Pemain
    if (mode == ModeMain::DuaPemain) {
        pemain.setNama(extra.nama1.empty() ? "Pemain 1" : extra.nama1);
        pemain2.setNama(extra.nama2.empty() ? "Pemain 2" : extra.nama2);
    } else {
        pemain.setNama("Pemain 1");
    }

    pemain.batalkanTembakan();
    pemain2.batalkanTembakan();
    bot.batalkanTembakan();
    aturan.reset();

    extra.daftarToast.clear();
    extra.streakP1 = 0;
    extra.streakP2 = 0;

    tembakanManusia = 0;
    bolaMasukManusia = 0;
    pelanggaranManusia = 0;
    tingkatBot = kesulitanAwalDari(extra.pilihanKesulitan);
    bot.setTingkatKesulitan(tingkatBot);

    aktif = &pemain;
    pemain.setGiliran(true);
    pemain2.setGiliran(false);
    bot.setGiliran(false);

    tembakanBerjalan = false;
    notifSisa = 0.f;
    pemenang.clear();
    alasanMenang.clear();
    hoverMainLagi = hoverMenuSelesai = false;

    status = Status::Bermain;
    jam.restart();
}

void Billiard::bukaJeda() {
    Suara::jeda();
    Suara::jedakanMusik(true);
    aktif->batalkanTembakan();
    hoverJeda = false;
    hoverLanjutkan = hoverKeluarJeda = false;
    status = Status::Jeda;
}

void Billiard::lanjutDariJeda(){
    Suara::jeda();
    Suara::jedakanMusik(false);
    status = Status::Bermain;
    jam.restart();
}

void Billiard::keluarKeMenu() {
    aktif->batalkanTembakan();
    tembakanBerjalan = false;
    notifSisa = 0.f;
    extra.daftarToast.clear();
    hoverTombol = false;
    hoverVsBot = false;
    extra.buka = false;
    status = Status::Menu;
}

void Billiard::gantiGiliran() {
    Pemain* lawan = lawanDari(aktif);
    aktif->setGiliran(false);
    lawan->setGiliran(true);
    aktif = lawan;
    if (aktif == &bot) bot.siapkanGiliran();
}

void Billiard::selesaiTembakan() {
    tembakanBerjalan = false;

    std::vector<int> daftarMasuk = meja.ambilBolaMasuk();
    int jumlahBolaMasuk = (int)daftarMasuk.size();

    for (int nomor : daftarMasuk) {
        for (const Bola& b : meja.daftarBola()) {
            if (b.nomor() == nomor) {
                aturan.bolaMasuk(b);
                break;
            }
        }
    }

    if (meja.ambilBolaPutihMasuk()) {
        if (Bola* putih = meja.bolaPutih())
            aturan.bolaMasuk(*putih);
    }
    int kontak = meja.ambilKontakPertama();
    if (kontak != -1)
        aturan.catatKontakPertama(kontak);

    Pemain* lawan = lawanDari(aktif);
    bool belumPunyaKelompok = (aktif->kelompok() == Kelompok::belum);
    int masukSebelum = aktif->jumlahMasuk();

    HasilGiliran hasil = aturan.evaluasi(*aktif, *lawan, meja);
    int& streakAktif = (aktif == &pemain) ? extra.streakP1 : extra.streakP2;

    if (aktif == &pemain)
        perbaruiKesulitanBot(hasil, aktif->jumlahMasuk() - masukSebelum);

    if (hasil == HasilGiliran::PenembakMenang) {
        pemenang = aktif->nama();
        alasanMenang = aktif->nama() + ": " + aturan.alasanTerakhir() + ".";
        Suara::menang();
        status = Status::Selesai;
        return;
    }

    if (hasil == HasilGiliran::PenembakKalah) {
        pemenang = lawan->nama();
        alasanMenang = aktif->nama() + ": " + aturan.alasanTerakhir() + ".";
        Suara::kalah();
        status = Status::Selesai;
        return;
    }

    if (hasil == HasilGiliran::PelanggaranGantiGiliran) {
        streakAktif = 0;
        notifTeks = "Pelanggaran! " + aturan.alasanTerakhir() + ".";
        notifSisa = 3.5f;
        tambahToast("FOUL! SCRATCH!", sf::Color(255, 95, 95));
        Suara::pelanggaran();
        gantiGiliran();
        return;
    }

    // Trigger Combo Toast berdasarkan hasil tembakan
    if (hasil == HasilGiliran::LanjutMain && jumlahBolaMasuk > 0) {
        streakAktif += jumlahBolaMasuk;
        if (jumlahBolaMasuk >= 2) {
            tambahToast("DOUBLE POT! (+" + std::to_string(jumlahBolaMasuk) + ")", sf::Color(255, 215, 70));
        } else if (streakAktif >= 2) {
            tambahToast("ON FIRE! " + std::to_string(streakAktif) + "x STREAK!", sf::Color(255, 150, 55));
        } else {
            tambahToast("NICE SHOT!", sf::Color(98, 230, 145));
        }
    } else {
        streakAktif = 0;
        if (jumlahBolaMasuk == 0) {
            tambahToast("MISS!", sf::Color(185, 192, 205));
        }
    }

    std::string info;
    if (belumPunyaKelompok && aktif->kelompok() != Kelompok::belum) {
        info = aktif->nama() + " mendapat bola " + namaKelompok(aktif->kelompok()) +
               "  |  " + lawan->nama() + " mendapat bola " + namaKelompok(lawan->kelompok());
    }

    if (aturan.alasanTerakhir() == "Memasukkan bola lawan") {
        if (!info.empty()) info += "  |  ";
        info += "Memasukkan bola lawan";
        if (hasil != HasilGiliran::LanjutMain) info += " (giliran pindah)";
    }

    if (!info.empty()) {
        notifTeks = info;
        notifSisa = 3.5f;
    }

    if (hasil != HasilGiliran::LanjutMain) gantiGiliran();
}

void Billiard::update(float dt) {
    if (status != Status::Bermain) return;

    meja.update(dt);
    updateToast(dt);

    if (notifSisa > 0.f) notifSisa -= dt;

    if (!meja.semuaBolaBerhenti()) return;

    if (tembakanBerjalan) selesaiTembakan();
    if (status != Status::Bermain) return;

    Tembakan t;
    bool menembak = aktif->ambilTembakan(meja, window, t);

    stik.aturBidik(aktif->bidikSaatIni());

    if (menembak) {
        if (Bola* putih = meja.bolaPutih()) {
            stik.aturBidik(t);
            stik.pukul(*putih);
            tembakanBerjalan = true;
        }
    }
}

void Billiard::render() {
    if (status == Status::Menu) {
        if (extra.buka) {
            gambarLayarPengaturan(window, font, adaFont);
            return;
        }
        renderMenu();
        return;
    }
    if (status == Status::Aturan) {
        renderAturan();
        return;
    }

    window.clear(sf::Color(22, 25, 31));
    meja.gambar(window);

    if (status == Status::Bermain && meja.semuaBolaBerhenti()) {
        if (Bola* putih = meja.bolaPutih())
            stik.gambar(window, *putih, meja);
    }

    gambarSemuaToast(window, font, adaFont);
    gambarPanelKelompok();
    if (status == Status::Bermain) gambarTombolJeda();
    gambarNotif();

    if (status == Status::Jeda) renderJeda();
    else if (status == Status::KonfirmasiKeluar) renderKonfirmasi();
    else if (status == Status::Selesai) renderSelesai();

    window.display();
}

void Billiard::gambarTombolJeda() {
    sf::Color warna = hoverJeda ? sf::Color(82, 188, 122) : sf::Color(44, 48, 58);
    gambarRoundRect(window, sf::FloatRect(tombolJeda.left - 1.f, tombolJeda.top - 1.f, tombolJeda.width + 2.f, tombolJeda.height + 2.f),
                    13.f, sf::Color(70, 76, 88));
    gambarRoundRect(window, tombolJeda, 12.f, warna);

    float cx = tombolJeda.left + tombolJeda.width / 2.f;
    float cy = tombolJeda.top + tombolJeda.height / 2.f;
    for (int i = 0; i < 2; ++i){
        sf::RectangleShape batang({5.f, 16.f});
        batang.setOrigin(2.5f, 8.f);
        batang.setPosition(cx + (i == 0 ? -5.f : 5.f), cy);
        batang.setFillColor(sf::Color::White);
        window.draw(batang);
    }
}

void Billiard::gambarPanelKelompok() {
    const Pemain* daftar[2] = { &pemain, pemainKedua() };

    for (int i = 0; i < 2; ++i) {
        const Pemain& p = *daftar[i];
        sf::FloatRect kartu(i == 0 ? 50.f : 650.f, 542.f, 300.f, 46.f);

        sf::Color borderCol = (aktif == &p) ? sf::Color(86, 198, 128) : sf::Color(55, 60, 72);
        gambarRoundRect(window,
            sf::FloatRect(kartu.left - 1.5f, kartu.top - 1.5f, kartu.width + 3.f, kartu.height + 3.f),
            24.f, borderCol);
        gambarRoundRect(window, kartu, 23.f, sf::Color(28, 31, 38));
        gambarIkonKelompok(window, {kartu.left + 26.f, kartu.top + 23.f}, 12.f, p.kelompok());

        if (adaFont) {
            sf::Text nama(p.nama(), font, 14);
            nama.setFillColor(sf::Color::White);
            nama.setPosition(kartu.left + 48.f, kartu.top + 5.f);
            window.draw(nama);

            std::string ket;
            if (p.kelompok() == Kelompok::belum) {
                ket = (mode == ModeMain::VsBot && &p == &bot)
                    ? std::string("Bot ") + std::to_string((int)(tingkatBot * 100.f + 0.5f)) + "%"
                    : "Kelompok belum ditentukan";
            } else {
                int sisa = meja.sisaBola(p.kelompok());
                ket = std::string(namaKelompok(p.kelompok())) + "  " +
                      std::to_string(7 - sisa) + "/7";
                if (sisa == 0) ket += "  | Target: BOLA 8";
                if (mode == ModeMain::VsBot && &p == &bot) {
                    int persen = (int)(tingkatBot * 100.f + 0.5f);
                    ket += "  (Bot " + std::to_string(persen) + "%)";
                }
            }

            sf::Text teksKet(ket, font, 12);
            teksKet.setFillColor(sf::Color(160, 166, 178));
            teksKet.setPosition(kartu.left + 48.f, kartu.top + 24.f);
            window.draw(teksKet);
        }
    }
}

void Billiard::gambarNotif() {
    if (notifSisa <= 0.f || !adaFont) return;

    float a = std::min(1.f, notifSisa / 0.6f);
    sf::FloatRect kartu(200.f, 14.f, 600.f, 42.f);
    bool isFoul = (notifTeks.find("Pelanggaran") != std::string::npos);
    bool isBolaLawan = (notifTeks.find("Memasukkan bola lawan") != std::string::npos);

    sf::Color warna = isFoul ? sf::Color(220, 85, 85)
                    : isBolaLawan ? sf::Color(230, 165, 65)
                    : sf::Color(86, 198, 128);
    sf::Color border(warna.r, warna.g, warna.b, (sf::Uint8)(220 * a));
    gambarRoundRect(window, sf::FloatRect(kartu.left - 1.5f, kartu.top - 1.5f, kartu.width + 3.f, kartu.height + 3.f),
                    22.5f, border);
    gambarRoundRect(window, kartu, 21.f, sf::Color(28, 31, 38, (sf::Uint8)(240 * a)));

    sf::Text t(notifTeks, font, 15);
    sf::Color warnaTeks = isFoul ? sf::Color(245, 110, 110)
                       : isBolaLawan ? sf::Color(240, 185, 90)
                       : sf::Color(86, 198, 128);
    t.setFillColor(sf::Color(warnaTeks.r, warnaTeks.g, warnaTeks.b, (sf::Uint8)(255 * a)));
    teksTengah(t, 500.f, 35.f);
    window.draw(t);
}

void Billiard::renderJeda() {
    sf::RectangleShape gelap({1000.f, 600.f});
    gelap.setFillColor(sf::Color(10, 12, 16, 175));
    window.draw(gelap);

    sf::FloatRect kartu(310.f, 140.f, 380.f, 320.f);
    gambarRoundRect(window, sf::FloatRect(kartu.left - 1.5f, kartu.top - 1.5f, kartu.width + 3.f, kartu.height + 3.f),
                    27.5f, sf::Color(65, 70, 82, 220));
    gambarRoundRect(window, kartu, 26.f, sf::Color(28, 31, 38, 248));

    if (adaFont) {
        sf::Text judul("JEDA", font, 42);
        judul.setFillColor(sf::Color(240, 242, 246));
        teksTengah(judul, 500.f, 195.f);
        window.draw(judul);

        sf::Text hint("Tekan ESC untuk melanjutkan", font, 13);
        hint.setFillColor(sf::Color(145, 152, 165));
        teksTengah(hint, 500.f, 422.f);
        window.draw(hint);
    }

    gambarTombol(window, font, adaFont, tombolLanjutkan, "Lanjutkan", 20,
                 sf::Color(82, 188, 122), sf::Color(98, 210, 140), hoverLanjutkan, 1);
    gambarTombol(window, font, adaFont, tombolKeluarJeda, "Keluar", 20,
                 sf::Color(44, 48, 58), sf::Color(62, 68, 80), hoverKeluarJeda,
                 4, sf::Color(75, 82, 95));
}

void Billiard::renderKonfirmasi() {
    sf::RectangleShape gelap({1000.f, 600.f});
    gelap.setFillColor(sf::Color(10, 12, 16, 185));
    window.draw(gelap);

    sf::FloatRect kartu(280.f, 170.f, 440.f, 240.f);
    gambarRoundRect(window, sf::FloatRect(kartu.left - 1.5f, kartu.top - 1.5f, kartu.width + 3.f, kartu.height + 3.f),
                    27.5f, sf::Color(65, 70, 82, 220));
    gambarRoundRect(window, kartu, 26.f, sf::Color(28, 31, 38, 248));

    if (adaFont) {
        sf::Text judul("KELUAR KE MENU?", font, 28);
        judul.setFillColor(sf::Color(240, 242, 246));
        teksTengah(judul, 500.f, 225.f);
        window.draw(judul);

        sf::Text ket("Permainan saat ini akan berakhir.", font, 15);
        ket.setFillColor(sf::Color(168, 174, 186));
        teksTengah(ket, 500.f, 270.f);
        window.draw(ket);
    }

    gambarTombol(window, font, adaFont, tombolYa, "YA", 20,
                 sf::Color(185, 65, 65), sf::Color(215, 80, 80), hoverYa);
    gambarTombol(window, font, adaFont, tombolTidak, "TIDAK", 20,
                 sf::Color(44, 48, 58), sf::Color(62, 68, 80), hoverTidak,
                 0, sf::Color(75, 82, 95));
}

void Billiard::renderSelesai() {
    sf::RectangleShape gelap({1000.f, 600.f});
    gelap.setFillColor(sf::Color(10, 12, 16, 185));
    window.draw(gelap);

    sf::FloatRect kartu(280.f, 150.f, 440.f, 300.f);
    gambarRoundRect(window, sf::FloatRect(kartu.left - 1.5f, kartu.top - 1.5f, kartu.width + 3.f, kartu.height + 3.f),
                    27.5f, sf::Color(86, 198, 128, 180));
    gambarRoundRect(window, kartu, 26.f, sf::Color(28, 31, 38, 248));

    if (adaFont) {
        sf::Text judul("PEMENANG", font, 40);
        judul.setFillColor(sf::Color(86, 198, 128));
        teksTengah(judul, 500.f, 205.f);
        window.draw(judul);

        sf::Text nama(pemenang, font, 42);
        nama.setFillColor(sf::Color::White);
        teksTengah(nama, 500.f, 262.f);
        window.draw(nama);

        sf::Text alasan(alasanMenang, font, 14);
        alasan.setFillColor(sf::Color(180, 186, 198));
        teksTengah(alasan, 500.f, 318.f);
        window.draw(alasan);
    }

    gambarTombol(window, font, adaFont, tombolMenuSelesai, "MENU", 18,
                 sf::Color(44, 48, 58), sf::Color(62, 68, 80), hoverMenuSelesai,
                 3, sf::Color(75, 82, 95));
    gambarTombol(window, font, adaFont, tombolMainLagi, "MAIN LAGI", 18,
                 sf::Color(82, 188, 122), sf::Color(98, 210, 140), hoverMainLagi, 1);
}

void Billiard::renderAturan() {
    window.clear(sf::Color(20, 23, 28));
    sf::FloatRect kartu(130.f, 65.f, 740.f, 470.f);

    gambarRoundRect(window, sf::FloatRect(kartu.left - 1.5f, kartu.top - 1.5f, kartu.width + 3.f, kartu.height + 3.f),
                    27.5f, sf::Color(55, 60, 72));
    gambarRoundRect(window, kartu, 26.f, sf::Color(28, 31, 38, 248));

    if (adaFont) {
        sf::Text j1("GAME", font, 38);
        j1.setFillColor(sf::Color(240, 242, 246));
        j1.setPosition(385.f, 92.f);
        window.draw(j1);

        sf::Text j2("RULES", font, 38);
        j2.setFillColor(sf::Color(86, 198, 128));
        j2.setPosition(505.f, 92.f);
        window.draw(j2);
    }

    sf::RectangleShape garisAtas({620.f, 1.5f});
    garisAtas.setPosition(190.f, 152.f);
    garisAtas.setFillColor(sf::Color(48, 53, 64));
    window.draw(garisAtas);

    // Ilustrasi kiri (digeser sedikit ke atas jika mode 2 Pemain agar muat kotak nama)
    float offsetY = (mode == ModeMain::DuaPemain) ? -25.f : 0.f;
    sf::Vector2f posPutih(285.f, 250.f + offsetY);
    float sudutIlustrasi = 0.52f;
    sf::Vector2f dir(std::cos(sudutIlustrasi), std::sin(sudutIlustrasi));

    for (int i = 1; i <= 8; ++i) {
        sf::CircleShape dot(1.8f);
        dot.setOrigin(1.8f, 1.8f);
        dot.setPosition(posPutih + dir * (16.f + i * 11.f));
        dot.setFillColor(sf::Color(255, 255, 255, 160));
        window.draw(dot);
    }

    sf::RectangleShape stikIlus({135.f, 6.f});
    stikIlus.setOrigin(0.f, 3.f);
    stikIlus.setPosition(posPutih - dir * 22.f);
    stikIlus.setRotation(sudutIlustrasi * 180.f / 3.14159265f + 180.f);
    stikIlus.setFillColor(sf::Color(200, 155, 95));
    window.draw(stikIlus);

    gambarBolaHias(window, font, false, posPutih, 12.f, sf::Color(242, 242, 242), 0);

    sf::Color warnaTri[6] = {
        sf::Color(240, 200, 0),
        sf::Color(0, 85, 210), sf::Color(210, 45, 45),
        sf::Color(130, 50, 175), sf::Color(235, 125, 25), sf::Color(25, 150, 75)
    };
    int kIdx = 0;
    for (int b = 0; b < 3; ++b) {
        for (int j = 0; j <= b; ++j) {
            float bx = 378.f + b * 20.f;
            float by = 325.f + offsetY + (j - b / 2.f) * 23.f;
            gambarBolaHias(window, font, false, {bx, by}, 10.5f, warnaTri[kIdx], 0, kIdx == 4);
            kIdx++;
        }
    }

    // Kotak Input Nama Pemain 1 & Pemain 2 (Khusus Mode 2 Pemain)
    if (mode == ModeMain::DuaPemain) {
        if (adaFont) {
            sf::Text lblNama("NAMA PEMAIN (KLIK UNTUK UBAH)", font, 11);
            lblNama.setFillColor(sf::Color(155, 162, 175));
            lblNama.setPosition(180.f, 372.f);
            window.draw(lblNama);
        }

        const sf::FloatRect kotak[2] = { extra.kotakNama1, extra.kotakNama2 };
        const std::string isi[2] = { extra.nama1, extra.nama2 };
        for (int i = 0; i < 2; ++i) {
            bool aktifKotak = (extra.fokusInput == i + 1);
            gambarRoundRect(window,
                sf::FloatRect(kotak[i].left - 1.5f, kotak[i].top - 1.5f, kotak[i].width + 3.f, kotak[i].height + 3.f),
                10.f, aktifKotak ? sf::Color(86, 198, 128) : sf::Color(65, 70, 82));
            gambarRoundRect(window, kotak[i], 9.f, sf::Color(36, 40, 48));

            if (adaFont) {
                std::string tampil = isi[i] + (aktifKotak ? "|" : "");
                sf::Text tNama(tampil, font, 13);
                tNama.setFillColor(sf::Color::White);
                tNama.setPosition(kotak[i].left + 10.f, kotak[i].top + 8.f);
                window.draw(tNama);
            }
        }
    }

    // Kolom kanan
    const char* judulAturan[3] = { "OBJECTIVE", "HOW TO PLAY", "PELANGGARAN" };
    const char* isiAturan[3] = {
        "Masukkan bola ke dalam lubang\nuntuk memenangkan permainan.",
        "Arahkan stik dan lakukan tembakan\nuntuk memasukkan bola.",
        "Bola putih masuk lubang: giliran\npindah. Bola lawan masuk hanya\nketerangan, bukan pelanggaran."
    };

    for (int i = 0; i < 3; ++i) {
        float y = 185.f + i * 85.f;
        sf::Vector2f ic(488.f, y + 18.f);

        sf::CircleShape lingkarIkon(15.f);
        lingkarIkon.setOrigin(15.f, 15.f);
        lingkarIkon.setPosition(ic);
        lingkarIkon.setFillColor(sf::Color(36, 40, 48));
        lingkarIkon.setOutlineThickness(1.5f);
        lingkarIkon.setOutlineColor(sf::Color(150, 158, 172));
        window.draw(lingkarIkon);

        if (i == 0) {
            sf::CircleShape c2(6.f);
            c2.setOrigin(6.f, 6.f);
            c2.setPosition(ic);
            c2.setFillColor(sf::Color::Transparent);
            c2.setOutlineThickness(1.5f);
            c2.setOutlineColor(sf::Color::White);
            window.draw(c2);
        } else if (i == 1) {
            sf::RectangleShape s({16.f, 2.5f});
            s.setOrigin(8.f, 1.25f);
            s.setPosition(ic);
            s.setRotation(-35.f);
            s.setFillColor(sf::Color::White);
            window.draw(s);
        } else if (adaFont) {
            sf::Text info("!", font, 16);
            info.setFillColor(sf::Color::White);
            teksTengah(info, ic.x, ic.y);
            window.draw(info);
        }

        if (adaFont) {
            sf::Text sub(judulAturan[i], font, 15);
            sub.setFillColor(sf::Color::White);
            sub.setPosition(518.f, y);
            window.draw(sub);

            sf::Text desc(isiAturan[i], font, 13);
            desc.setFillColor(sf::Color(168, 174, 186));
            desc.setPosition(518.f, y + 21.f);
            window.draw(desc);
        }
    }

    sf::RectangleShape garisBawah({620.f, 1.5f});
    garisBawah.setPosition(190.f, 445.f);
    garisBawah.setFillColor(sf::Color(48, 53, 64));
    window.draw(garisBawah);

    gambarTombol(window, font, adaFont, tombolKembali, "BACK", 16,
                 sf::Color(40, 44, 54), sf::Color(58, 64, 76), hoverKembali,
                 3, sf::Color(75, 82, 95));
    gambarTombol(window, font, adaFont, tombolLanjut, "START GAME", 16,
                 sf::Color(82, 188, 122), sf::Color(98, 210, 140), hoverLanjut, 1);

    window.display();
}

void Billiard::renderMenu() {
    sf::VertexArray bg(sf::Quads, 4);
    bg[0].position = {0.f, 0.f};      bg[0].color = sf::Color(22, 25, 31);
    bg[1].position = {1000.f, 0.f};   bg[1].color = sf::Color(22, 25, 31);
    bg[2].position = {1000.f, 600.f}; bg[2].color = sf::Color(15, 24, 24);
    bg[3].position = {0.f, 600.f};    bg[3].color = sf::Color(15, 24, 24);
    window.clear();
    window.draw(bg);

    gambarBolaHias(window, font, adaFont, {65.f,  55.f}, 56.f, sf::Color(235, 195, 35), 0);
    gambarBolaHias(window, font, adaFont, {895.f, 95.f}, 42.f, sf::Color(35, 130, 75),  6, true);
    gambarBolaHias(window, font, adaFont, {90.f,  535.f}, 60.f, sf::Color(115, 55, 150), 4);
    gambarBolaHias(window, font, adaFont, {935.f, 515.f}, 44.f, sf::Color(195, 50, 50),  3);

    sf::RectangleShape gKiri({75.f, 2.f});
    gKiri.setPosition(392.f, 142.f);
    gKiri.setFillColor(sf::Color(65, 72, 84));
    window.draw(gKiri);

    sf::RectangleShape gKanan({75.f, 2.f});
    gKanan.setPosition(533.f, 142.f);
    gKanan.setFillColor(sf::Color(65, 72, 84));
    window.draw(gKanan);

    gambarBolaHias(window, font, adaFont, {500.f, 142.f}, 20.f, sf::Color(24, 26, 30), 8);

    if (adaFont) {
        sf::Text tGame("GAME", font, 54);
        tGame.setFillColor(sf::Color(240, 242, 246));
        tGame.setPosition(252.f, 174.f);
        window.draw(tGame);

        sf::Text tBil("BILLIARD", font, 54);
        tBil.setFillColor(sf::Color(86, 198, 128));
        tBil.setPosition(442.f, 174.f);
        window.draw(tBil);

        sf::RectangleShape sKiri({45.f, 1.5f});
        sKiri.setPosition(350.f, 256.f);
        sKiri.setFillColor(sf::Color(65, 72, 84));
        window.draw(sKiri);

        sf::RectangleShape sKanan({45.f, 1.5f});
        sKanan.setPosition(605.f, 256.f);
        sKanan.setFillColor(sf::Color(65, 72, 84));
        window.draw(sKanan);

        sf::Text sub("K E L O M P O K   0 1", font, 15);
        sub.setFillColor(sf::Color(180, 186, 198));
        teksTengah(sub, 500.f, 256.f);
        window.draw(sub);
    }

    gambarTombol(window, font, adaFont, tombolMulai, "2 PEMAIN", 20,
                 sf::Color(82, 188, 122), sf::Color(98, 210, 140), hoverTombol, 1);
    gambarTombol(window, font, adaFont, tombolVsBot, "VS BOT", 20,
                 sf::Color(40, 44, 54), sf::Color(58, 64, 76), hoverVsBot,
                 2, sf::Color(75, 82, 95));
    gambarTombol(window, font, adaFont, extra.tombolMenu, "PENGATURAN", 18,
                 sf::Color(40, 44, 54), sf::Color(58, 64, 76), extra.hMenu,
                 0, sf::Color(75, 82, 95));

    if (adaFont) {
        sf::Text i1("Selamat datang di Game Billiard!", font, 14);
        i1.setFillColor(sf::Color(135, 142, 155));
        teksTengah(i1, 500.f, 500.f);
        window.draw(i1);
    }

    window.display();
}
