#include <iostream>

using namespace std;

const int JUMLAH_BLOK   = 5;
const int JUMLAH_PROSES = 5;
const int JUMLAH_DISK   = 8;

struct HasilAlokasi {
    int prosesId;
    int ukuranProses;
    int nomorBlok;
    int sisaRuangBlok;
};

struct RingkasanMemori {
    HasilAlokasi tabel[JUMLAH_PROSES];
    int jumlahBerhasil;
    int jumlahGagal;
    int totalSisaMemori;
    int blokP1;
};

struct LangkahDisk {
    int dari;
    int ke;
    int jarak;
};

struct RingkasanDisk {
    LangkahDisk langkah[JUMLAH_DISK];
    int totalSeek;
};

int hitungAbs(int x) {
    return (x < 0) ? -x : x;
}

int panjangTeks(const char teks[]) {
    int len = 0;
    while (teks[len] != '\0') {
        len++;
    }
    return len;
}

int panjangAngka(int n) {
    if (n == 0) return 1;
    int len = 0;
    if (n < 0) {
        len++;
        n = -n;
    }
    while (n > 0) {
        len++;
        n /= 10;
    }
    return len;
}

void cetakSpasi(int jumlah) {
    for (int i = 0; i < jumlah; i++) {
        cout << ' ';
    }
}

void cetakAngkaKanan(int angka, int lebar) {
    cetakSpasi(lebar - panjangAngka(angka));
    cout << angka;
}

void cetakDesimal2(int pembilang, int penyebut) {
    int skala100 = (pembilang * 100 + (penyebut / 2)) / penyebut;
    int bulat = skala100 / 100;
    int desimal = skala100 % 100;

    cout << bulat << ".";
    if (desimal < 10) {
        cout << "0";
    }
    cout << desimal;
}

bool validasiNPM(const char npm[]) {
    if (panjangTeks(npm) != 10) return false;
    for (int i = 0; i < 10; i++) {
        if (npm[i] < '0' || npm[i] > '9') return false;
    }
    return true;
}

RingkasanMemori jalankanFirstFit(const int blokAwal[], const int proses[]) {
    int sisaBlok[JUMLAH_BLOK];
    for (int i = 0; i < JUMLAH_BLOK; i++) {
        sisaBlok[i] = blokAwal[i];
    }

    RingkasanMemori hasil;
    hasil.jumlahBerhasil = 0;
    hasil.jumlahGagal = 0;
    hasil.blokP1 = -1;

    for (int i = 0; i < JUMLAH_PROSES; i++) {
        int indeksTerpilih = -1;
        for (int j = 0; j < JUMLAH_BLOK; j++) {
            if (sisaBlok[j] >= proses[i]) {
                indeksTerpilih = j;
                break;
            }
        }

        hasil.tabel[i].prosesId = i + 1;
        hasil.tabel[i].ukuranProses = proses[i];

        if (indeksTerpilih != -1) {
            sisaBlok[indeksTerpilih] -= proses[i];
            hasil.tabel[i].nomorBlok = indeksTerpilih + 1;
            hasil.tabel[i].sisaRuangBlok = sisaBlok[indeksTerpilih];
            hasil.jumlahBerhasil++;
            if (i == 0) hasil.blokP1 = indeksTerpilih + 1;
        } else {
            hasil.tabel[i].nomorBlok = -1;
            hasil.tabel[i].sisaRuangBlok = -1;
            hasil.jumlahGagal++;
        }
    }

    hasil.totalSisaMemori = 0;
    for (int i = 0; i < JUMLAH_BLOK; i++) {
        hasil.totalSisaMemori += sisaBlok[i];
    }
    return hasil;
}

RingkasanMemori jalankanBestFit(const int blokAwal[], const int proses[]) {
    int sisaBlok[JUMLAH_BLOK];
    for (int i = 0; i < JUMLAH_BLOK; i++) {
        sisaBlok[i] = blokAwal[i];
    }

    RingkasanMemori hasil;
    hasil.jumlahBerhasil = 0;
    hasil.jumlahGagal = 0;
    hasil.blokP1 = -1;

    for (int i = 0; i < JUMLAH_PROSES; i++) {
        int indeksTerpilih = -1;
        for (int j = 0; j < JUMLAH_BLOK; j++) {
            if (sisaBlok[j] >= proses[i]) {
                if (indeksTerpilih == -1 || sisaBlok[j] < sisaBlok[indeksTerpilih]) {
                    indeksTerpilih = j;
                }
            }
        }

        hasil.tabel[i].prosesId = i + 1;
        hasil.tabel[i].ukuranProses = proses[i];

        if (indeksTerpilih != -1) {
            sisaBlok[indeksTerpilih] -= proses[i];
            hasil.tabel[i].nomorBlok = indeksTerpilih + 1;
            hasil.tabel[i].sisaRuangBlok = sisaBlok[indeksTerpilih];
            hasil.jumlahBerhasil++;
            if (i == 0) hasil.blokP1 = indeksTerpilih + 1;
        } else {
            hasil.tabel[i].nomorBlok = -1;
            hasil.tabel[i].sisaRuangBlok = -1;
            hasil.jumlahGagal++;
        }
    }

    hasil.totalSisaMemori = 0;
    for (int i = 0; i < JUMLAH_BLOK; i++) {
        hasil.totalSisaMemori += sisaBlok[i];
    }
    return hasil;
}

void tampilkanTabelMemori(const char namaAlgoritma[], const RingkasanMemori& hasil) {
    cout << "\n--- Hasil Alokasi: " << namaAlgoritma << " ---\n";
    cout << "+------------+---------------+---------------+------------------+\n";
    cout << "| Process ID | Ukuran Proses |  Status/Blok  | Sisa Ruang Blok  |\n";
    cout << "+------------+---------------+---------------+------------------+\n";

    for (int i = 0; i < JUMLAH_PROSES; i++) {
        const HasilAlokasi& row = hasil.tabel[i];

        cout << "| P" << row.prosesId;
        cetakSpasi(10 - (1 + panjangAngka(row.prosesId)));

        cout << " | ";
        cetakSpasi(13 - (panjangAngka(row.ukuranProses) + 3));
        cout << row.ukuranProses << " KB";

        cout << " | ";
        if (row.nomorBlok != -1) {
            cout << "Blok " << row.nomorBlok;
            cetakSpasi(13 - (5 + panjangAngka(row.nomorBlok)));
        } else {
            cout << "Gagal";
            cetakSpasi(13 - 5);
        }

        cout << " | ";
        if (row.nomorBlok != -1) {
            cetakSpasi(16 - (panjangAngka(row.sisaRuangBlok) + 3));
            cout << row.sisaRuangBlok << " KB";
        } else {
            cetakSpasi(15);
            cout << "-";
        }
        cout << " |\n";
    }

    cout << "+------------+---------------+---------------+------------------+\n";
    cout << "Jumlah Proses Berhasil             : " << hasil.jumlahBerhasil << "\n";
    cout << "Jumlah Proses Gagal (Frag. Ekst.)  : " << hasil.jumlahGagal << "\n";
    cout << "Total Sisa Memori Kosong           : " << hasil.totalSisaMemori << " KB\n";
}

RingkasanDisk jalankanFCFS(int headAwal, const int antrean[]) {
    RingkasanDisk hasil;
    hasil.totalSeek = 0;
    int posisiSekarang = headAwal;

    for (int i = 0; i < JUMLAH_DISK; i++) {
        int tujuan = antrean[i];
        int jarak = hitungAbs(posisiSekarang - tujuan);

        hasil.langkah[i].dari = posisiSekarang;
        hasil.langkah[i].ke = tujuan;
        hasil.langkah[i].jarak = jarak;

        hasil.totalSeek += jarak;
        posisiSekarang = tujuan;
    }

    return hasil;
}

RingkasanDisk jalankanSSTF(int headAwal, const int antrean[]) {
    RingkasanDisk hasil;
    hasil.totalSeek = 0;
    int posisiSekarang = headAwal;

    bool sudahDilayani[JUMLAH_DISK];
    for (int i = 0; i < JUMLAH_DISK; i++) {
        sudahDilayani[i] = false;
    }

    for (int step = 0; step < JUMLAH_DISK; step++) {
        int indeksTerdekat = -1;
        int jarakMinimum = 0;

        for (int i = 0; i < JUMLAH_DISK; i++) {
            if (!sudahDilayani[i]) {
                int jarak = hitungAbs(posisiSekarang - antrean[i]);
                if (indeksTerdekat == -1 || jarak < jarakMinimum) {
                    jarakMinimum = jarak;
                    indeksTerdekat = i;
                }
            }
        }

        sudahDilayani[indeksTerdekat] = true;
        int tujuan = antrean[indeksTerdekat];

        hasil.langkah[step].dari = posisiSekarang;
        hasil.langkah[step].ke = tujuan;
        hasil.langkah[step].jarak = jarakMinimum;

        hasil.totalSeek += jarakMinimum;
        posisiSekarang = tujuan;
    }

    return hasil;
}

void tampilkanHasilDisk(const char namaAlgoritma[], const RingkasanDisk& hasil) {
    cout << "\n--- Hasil Penjadwalan Disk: " << namaAlgoritma << " ---\n";
    cout << "+---------+------------------+------------------+---------------------------+\n";
    cout << "| Langkah | Silinder Awal    | Silinder Tujuan  | Jarak (|Awal - Tujuan|)   |\n";
    cout << "+---------+------------------+------------------+---------------------------+\n";

    for (int i = 0; i < JUMLAH_DISK; i++) {
        const LangkahDisk& l = hasil.langkah[i];

        cout << "| ";
        cetakAngkaKanan(i + 1, 7);
        cout << " | ";
        cetakAngkaKanan(l.dari, 16);
        cout << " | ";
        cetakAngkaKanan(l.ke, 16);
        cout << " | ";

        cout << "|" << l.dari << " - " << l.ke << "| = " << l.jarak;
        int lenRumus = 8 + panjangAngka(l.dari) + panjangAngka(l.ke) + panjangAngka(l.jarak);
        cetakSpasi(25 - lenRumus);
        cout << " |\n";
    }

    cout << "+---------+------------------+------------------+---------------------------+\n";
    cout << "Urutan Pergerakan Head : " << hasil.langkah[0].dari;
    for (int i = 0; i < JUMLAH_DISK; i++) {
        cout << " -> " << hasil.langkah[i].ke;
    }
    cout << "\n";
    cout << "Total Seek Distance    : " << hasil.totalSeek << " silinder\n";
    cout << "Rata-rata Perpindahan  : ";
    cetakDesimal2(hasil.totalSeek, JUMLAH_DISK);
    cout << " silinder/permintaan\n";
}

int main() {
    cout << "=================================================================\n";
    cout << "   SIMULASI MANAJEMEN MEMORI & MASS STORAGE - UAP SISTEM OPERASI \n";
    cout << "=================================================================\n";

    char npm[100];
    while (true) {
        cout << "Masukkan 10 digit NPM: ";
        cin >> npm;
        if (validasiNPM(npm)) {
            break;
        }
        cout << "Input tidak valid! NPM harus terdiri dari tepat 10 digit angka.\n\n";
    }

    int blokMemori[JUMLAH_BLOK] = {100, 500, 200, 300, 600};
    int baseBlok[JUMLAH_BLOK];
    baseBlok[0] = 0;
    for (int i = 1; i < JUMLAH_BLOK; i++) {
        baseBlok[i] = baseBlok[i - 1] + blokMemori[i - 1];
    }

    int ukuranProses[JUMLAH_PROSES];
    for (int i = 0; i < JUMLAH_PROSES; i++) {
        int digit = npm[9 - i] - '0';
        if (digit == 0) digit = 10;
        ukuranProses[i] = digit * 50;
    }

    const int headAwal = 53;
    int antreanSilinder[JUMLAH_DISK];
    for (int i = 0; i < JUMLAH_DISK; i++) {
        int digit = npm[9 - i] - '0';
        antreanSilinder[i] = (digit == 0) ? 190 : (digit * 19);
    }

    cout << "\n=================================================================\n";
    cout << "1. MAIN MEMORY MANAGEMENT (FIRST-FIT & BEST-FIT)\n";
    cout << "=================================================================\n";

    cout << "\nDaftar Blok Memori Awal (Total: 1700 KB):\n";
    for (int i = 0; i < JUMLAH_BLOK; i++) {
        cout << "  Blok " << (i + 1) << " : ";
        cetakAngkaKanan(blokMemori[i], 3);
        cout << " KB (Base Register: ";
        cetakAngkaKanan(baseBlok[i], 4);
        cout << " KB)\n";
    }

    cout << "\nDaftar Proses (dihasilkan dari 5 digit terakhir NPM: ";
    for (int i = 9; i >= 5; i--) {
        cout << npm[i];
        if (i > 5) cout << ", ";
    }
    cout << "):\n";
    for (int i = 0; i < JUMLAH_PROSES; i++) {
        cout << "  P" << (i + 1) << "     : ";
        cetakAngkaKanan(ukuranProses[i], 3);
        cout << " KB\n";
    }

    RingkasanMemori hasilFirstFit = jalankanFirstFit(blokMemori, ukuranProses);
    RingkasanMemori hasilBestFit  = jalankanBestFit(blokMemori, ukuranProses);

    tampilkanTabelMemori("First-Fit", hasilFirstFit);
    tampilkanTabelMemori("Best-Fit", hasilBestFit);

    cout << "\n--- Uji Proteksi Memori (Berdasarkan Hasil Best-Fit pada P1) ---\n";
    const int alamatLogika = 150;
    int limitRegister = ukuranProses[0];

    if (hasilBestFit.blokP1 != -1) {
        int baseRegister = baseBlok[hasilBestFit.blokP1 - 1];
        cout << "Proses Diuji          : P1 (ditempatkan di Blok " << hasilBestFit.blokP1 << ")\n";
        cout << "Base Register         : " << baseRegister << " KB\n";
        cout << "Limit Register        : " << limitRegister << " KB\n";
        cout << "Alamat Logika         : " << alamatLogika << " KB\n";

        if (alamatLogika < limitRegister) {
            int alamatFisik = alamatLogika + baseRegister;
            cout << "Validasi              : " << alamatLogika << " KB < " << limitRegister << " KB\n";
            cout << "Status Akses          : Sah\n";
            cout << "Alamat Fisik          : " << alamatLogika << " + " << baseRegister
                 << " = " << alamatFisik << " KB\n";
        } else {
            cout << "Validasi              : " << alamatLogika << " KB >= " << limitRegister << " KB\n";
            cout << "Status Akses          : Error: Trap (Alamat Logika melampaui Limit Register)\n";
            cout << "Alamat Fisik          : Tidak dapat diakses\n";
        }
    } else {
        cout << "Status Akses          : Error: Trap (P1 gagal dialokasikan ke memori)\n";
    }

    cout << "\n=================================================================\n";
    cout << "2. MASS STORAGE MANAGEMENT (FCFS & SSTF)\n";
    cout << "=================================================================\n";
    cout << "Jumlah Silinder Disk : 200 silinder (0 - 199)\n";
    cout << "Posisi Awal Head     : Silinder " << headAwal << "\n";
    cout << "Antrean Permintaan   : ";
    for (int i = 0; i < JUMLAH_DISK; i++) {
        cout << antreanSilinder[i];
        if (i + 1 < JUMLAH_DISK) cout << ", ";
        else cout << "\n";
    }

    RingkasanDisk hasilFCFS = jalankanFCFS(headAwal, antreanSilinder);
    RingkasanDisk hasilSSTF = jalankanSSTF(headAwal, antreanSilinder);

    tampilkanHasilDisk("FCFS (First-Come, First-Served)", hasilFCFS);
    tampilkanHasilDisk("SSTF (Shortest Seek Time First)", hasilSSTF);

    cout << "\n=================================================================\n";
    cout << "3. RINGKASAN EVALUASI OTOMATIS (NPM: " << npm << ")\n";
    cout << "=================================================================\n";

    cout << "- Evaluasi Memori : ";
    if (hasilFirstFit.jumlahBerhasil > hasilBestFit.jumlahBerhasil) {
        cout << "First-Fit lebih optimal karena meloloskan lebih banyak proses ("
             << hasilFirstFit.jumlahBerhasil << " vs " << hasilBestFit.jumlahBerhasil << " proses).\n";
    } else if (hasilBestFit.jumlahBerhasil > hasilFirstFit.jumlahBerhasil) {
        cout << "Best-Fit lebih optimal karena meloloskan lebih banyak proses ("
             << hasilBestFit.jumlahBerhasil << " vs " << hasilFirstFit.jumlahBerhasil << " proses).\n";
    } else {
        cout << "Seimbang, First-Fit dan Best-Fit sama-sama meloloskan "
             << hasilFirstFit.jumlahBerhasil << " dari 5 proses ke memori.\n";
    }

    int selisihSeek = hitungAbs(hasilFCFS.totalSeek - hasilSSTF.totalSeek);
    cout << "- Evaluasi Disk   : ";
    if (hasilSSTF.totalSeek < hasilFCFS.totalSeek) {
        cout << "SSTF lebih optimal dengan Total Seek Distance terkecil ("
             << hasilSSTF.totalSeek << " vs " << hasilFCFS.totalSeek
             << " silinder), selisih " << selisihSeek << " silinder.\n";
    } else if (hasilFCFS.totalSeek < hasilSSTF.totalSeek) {
        cout << "FCFS lebih optimal dengan Total Seek Distance terkecil ("
             << hasilFCFS.totalSeek << " vs " << hasilSSTF.totalSeek
             << " silinder), selisih " << selisihSeek << " silinder.\n";
    } else {
        cout << "Seimbang, FCFS dan SSTF menghasilkan Total Seek Distance yang sama ("
             << hasilFCFS.totalSeek << " silinder, selisih 0 silinder).\n";
    }

    cout << "=================================================================\n";
    return 0;
}
