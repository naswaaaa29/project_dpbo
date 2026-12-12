#include "meja.h"
#include <cmath>
#include "suara.h"
#include <algorithm>

Meja::Meja(sf::Vector2f posisi, sf::Vector2f ukuran)
    : pos(posisi), ukuran(ukuran) {
    buatLubang();
}

sf::FloatRect Meja::areaMain() const {
    return sf::FloatRect(pos.x + tepi, pos.y + tepi,
                         ukuran.x - 2.f * tepi, ukuran.y - 2.f * tepi);
}

void Meja::buatLubang() {
    sf::FloatRect m = areaMain();
    float r = 20.f;
    float left = m.left, right = m.left + m.width;
    float top  = m.top,  bottom = m.top + m.height;
    float midX = m.left + m.width / 2.f;

    lubang.clear();
    lubang.emplace_back(sf::Vector2f(left,  top),    r);
    lubang.emplace_back(sf::Vector2f(midX,  top),    r);
    lubang.emplace_back(sf::Vector2f(right, top),    r);
    lubang.emplace_back(sf::Vector2f(left,  bottom), r);
    lubang.emplace_back(sf::Vector2f(midX,  bottom), r);
    lubang.emplace_back(sf::Vector2f(right, bottom), r);
}

void Meja::susunBola() {
    bola.clear();
    masukTerakhir.clear();
    putihMasukTerakhir = false;
    kontakPertamaTerakhir = -1;
    sf::FloatRect m = areaMain();
    float cy = m.top + m.height / 2.f;
    float r = 11.f;

    // bola putih di area break (kiri)
    bola.emplace_back(0, Jenis::putih,
                      sf::Vector2f(m.left + m.width * 0.25f, cy));

    // 15 bola, apex menghadap bola putih; no.8 di tengah
    int urutan[15] = { 1, 9, 2, 10, 8, 3, 11, 4, 12, 5, 13, 6, 14, 7, 15 };
    float apexX = m.left + m.width * 0.70f;
    float dx = r * std::sqrt(3.f);  // jarak antar baris
    float dy = 2.f * r;             // jarak antar bola dalam satu baris

    int idx = 0;
    for (int baris = 0; baris < 5; ++baris) {
        float x = apexX + baris * dx;
        for (int j = 0; j <= baris; ++j) {
            float y = cy + (j - baris / 2.f) * dy;
            int nomor = urutan[idx++];
            Jenis jn = (nomor == 8) ? Jenis::hitam
                     : (nomor <  8) ? Jenis::polos
                                    : Jenis::strip;
            bola.emplace_back(nomor, jn, sf::Vector2f(x, y));
        }
    }
}

void Meja::update(float dt) {
    const float langkahMaks = 1.f / 120.f;
    int jumlahLangkah = (int)std::ceil(dt / langkahMaks);
    if (jumlahLangkah < 1) jumlahLangkah = 1;
    float h = dt / jumlahLangkah;

    for (int i = 0; i < jumlahLangkah; ++i) {
        for (auto& b : bola) b.gerak(h);
        for (auto& b : bola) b.cekDinding(areaMain());
        cekTabrakanBola();
        cekLubang();
    }
}

void Meja::cekTabrakanBola() {
    for (size_t i = 0; i < bola.size(); ++i) {
        for (size_t j = i + 1; j < bola.size(); ++j) {
            bool kena = bola[i].tabrak(bola[j]);
            if (kena && kontakPertamaTerakhir == -1) {
                if (bola[i].jenis() == Jenis::putih)
                    kontakPertamaTerakhir = bola[j].nomor();
                else if (bola[j].jenis() == Jenis::putih)
                    kontakPertamaTerakhir = bola[i].nomor();
            }
        }
    }
}

void Meja::cekLubang() {
    for (auto& b : bola) {
        if (!b.diMeja()) continue;
        for (const auto& l : lubang) {
            if (l.cekBolaMasuk(b)) {
                if (b.jenis() == Jenis::putih) {
                	putihMasukTerakhir = true; // week 5 pencatatan bola putih masuk
                    Suara::bolaMasuk(true);
                    b.kembaliKeMeja(posisiAwalPutih());
                } else {
                    Suara::bolaMasuk(false);
                    masukTerakhir.push_back(b.nomor());
                    b.masukkan();
                }
                break;
            }
        }
    }
}

sf::Vector2f Meja::posisiAwalPutih() const {
    sf::FloatRect m = areaMain();
    float cy = m.top + m.height / 2.f;
    return {m.left + m.width * 0.25f, cy};
}

std::vector<int> Meja::ambilBolaMasuk() {
    std::vector<int> hasil = masukTerakhir;
    masukTerakhir.clear();
    return hasil;
}

bool Meja::ambilBolaPutihMasuk() {
    bool hasil = putihMasukTerakhir;
    putihMasukTerakhir = false;
    return hasil;
}

int Meja::ambilKontakPertama() {
    int hasil = kontakPertamaTerakhir;
    kontakPertamaTerakhir = -1;
    return hasil;
}

bool Meja::semuaBolaBerhenti() const{
    for (const auto& b : bola){
        if (b.bergerak()) return false;
    }
    return true;
}

Bola* Meja::bolaPutih() {
    for (auto& b : bola)
        if (b.jenis() == Jenis::putih) return &b;
    return nullptr;
}

static void gambarKotakBulatMeja(sf::RenderWindow& w, sf::FloatRect r, float rad, sf::Color col) {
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

void Meja::gambar(sf::RenderWindow& window) const {
    // 1. Bayangan luar meja
    gambarKotakBulatMeja(window,
        sf::FloatRect(pos.x - 4.f, pos.y + 4.f, ukuran.x + 8.f, ukuran.y + 4.f),
        28.f, sf::Color(0, 0, 0, 110));

    // 2. Bingkai kayu luar (cokelat tua) + list bevel hangat
    gambarKotakBulatMeja(window,
        sf::FloatRect(pos.x, pos.y, ukuran.x, ukuran.y),
        26.f, sf::Color(86, 52, 26));
    gambarKotakBulatMeja(window,
        sf::FloatRect(pos.x + 4.f, pos.y + 4.f, ukuran.x - 8.f, ukuran.y - 8.f),
        23.f, sf::Color(115, 72, 36));

    // 3. Ban / cushion hijau tua bagian dalam
    sf::FloatRect m = areaMain();
    gambarKotakBulatMeja(window,
        sf::FloatRect(m.left - 8.f, m.top - 8.f, m.width + 16.f, m.height + 16.f),
        14.f, sf::Color(28, 86, 46));

    // 4. Kain hijau utama meja
    sf::RectangleShape kain({m.width, m.height});
    kain.setPosition(m.left, m.top);
    kain.setFillColor(sf::Color(44, 126, 70));
    window.draw(kain);

    // 5. Bayangan dalam dari ban ke kain (efek kedalaman)
    sf::RectangleShape bayanganAtas({m.width, 10.f});
    bayanganAtas.setPosition(m.left, m.top);
    bayanganAtas.setFillColor(sf::Color(15, 45, 24, 90));
    window.draw(bayanganAtas);

    sf::RectangleShape bayanganKiri({10.f, m.height});
    bayanganKiri.setPosition(m.left, m.top);
    bayanganKiri.setFillColor(sf::Color(15, 45, 24, 70));
    window.draw(bayanganKiri);

    // 6. Titik diamond putih kecil di bingkai kayu (khas meja billiard)
    float midX = m.left + m.width / 2.f;
    float yAtas = pos.y + (m.top - pos.y) * 0.42f;
    float yBawah = m.top + m.height + (pos.y + ukuran.y - (m.top + m.height)) * 0.58f;
    for (int s = 0; s < 2; ++s) {
        float xStart = (s == 0) ? m.left : midX;
        float span = m.width / 2.f;
        for (int k = 1; k <= 3; ++k) {
            float dx = xStart + span * (k / 4.f);
            for (float dy : {yAtas, yBawah}) {
                sf::CircleShape dot(2.2f);
                dot.setOrigin(2.2f, 2.2f);
                dot.setPosition(dx, dy);
                dot.setFillColor(sf::Color(225, 210, 185, 180));
                window.draw(dot);
            }
        }
    }

    // 7. Ring kulit hitam di tiap lubang + lubang
    for (const auto& l : lubang) {
        sf::CircleShape ring(24.f);
        ring.setOrigin(24.f, 24.f);
        ring.setPosition(l.posisi());
        ring.setFillColor(sf::Color(22, 24, 28));
        window.draw(ring);
        l.gambar(window);
    }

    // 8. Semua bola
    for (const auto& b : bola) b.gambar(window);
}

    int Meja::sisaBola(Kelompok kelompok) const {
        int sisa = 0;

        for (const auto& b : bola) {
            if (!b.diMeja() || kelompok == Kelompok::belum)
                continue;

            if ((kelompok == Kelompok::polos && b.jenis() == Jenis::polos) ||
                (kelompok == Kelompok::strip && b.jenis() == Jenis::strip)) {
                sisa++;
            }
        }

        return sisa;
    }