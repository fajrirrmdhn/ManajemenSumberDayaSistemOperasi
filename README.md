$ cat > /tmp/README.generated.md <<'EOF'
# Manajemen Sumber Daya Sistem Operasi

Simulasi manajemen **main memory** dan **mass storage** untuk mata kuliah Sistem Operasi. Program dibuat dengan C++ dan dijalankan melalui terminal. Masukan berupa NPM 10 digit digunakan untuk menghasilkan ukuran proses dan antrean permintaan silinder secara dinamis.

## Fitur

### Main Memory Management

- Simulasi algoritma **First-Fit**.
- Simulasi algoritma **Best-Fit**.
- Tampilan alokasi proses beserta sisa ruang setiap blok memori.
- Proteksi memori menggunakan Base Register dan Limit Register.
- Perhitungan status akses dan alamat fisik dari alamat logika.
- Evaluasi otomatis antara First-Fit dan Best-Fit.

### Mass Storage Management

- Simulasi algoritma **FCFS (First-Come, First-Served)**.
- Simulasi algoritma **SSTF (Shortest Seek Time First)**.
- Tampilan urutan pergerakan head disk.
- Perhitungan total seek distance dan rata-rata perpindahan head.
- Evaluasi otomatis untuk menentukan metode dengan seek distance lebih kecil.

## Struktur Proyek

```text
.
├── main.cpp    # Implementasi simulasi manajemen memori dan disk
└── README.md   # Dokumentasi proyek
```

## Persyaratan

- Compiler C++ seperti `g++` dengan dukungan C++ standar.
- Terminal atau Command Prompt/PowerShell.

## Cara Menjalankan

### Linux atau macOS

```bash
git clone https://github.com/fajrirrmdhn/ManajemenSumberDayaSistemOperasi.git
cd ManajemenSumberDayaSistemOperasi
g++ main.cpp -o simulasi
./simulasi
```

### Windows dengan g++ (MinGW)

```powershell
git clone https://github.com/fajrirrmdhn/ManajemenSumberDayaSistemOperasi.git
cd ManajemenSumberDayaSistemOperasi
g++ main.cpp -o simulasi.exe
.\simulasi.exe
```

## Penggunaan

Saat program dijalankan, masukkan NPM yang terdiri tepat dari 10 digit angka.

```text
Masukkan 10 digit NPM: 2400000001
```

Program akan:

1. Mengambil lima digit terakhir NPM untuk membentuk ukuran lima proses.
2. Mengalokasikan proses ke blok memori berukuran 100, 500, 200, 300, dan 600 KB.
3. Menguji akses alamat logika P1 melalui Base Register dan Limit Register.
4. Mengambil delapan digit dari NPM untuk membentuk antrean permintaan silinder disk.
5. Menampilkan hasil perhitungan FCFS dan SSTF beserta evaluasinya.

## Konfigurasi Simulasi

Nilai berikut dapat diubah langsung pada `main.cpp`:

| Parameter | Nilai Awal | Keterangan |
|---|---:|---|
| Blok memori | 100, 500, 200, 300, 600 KB | Lima blok memori awal |
| Jumlah proses | 5 | Dibentuk dari lima digit terakhir NPM |
| Head awal disk | 53 | Posisi awal head disk |
| Antrean disk | 8 permintaan | Dibentuk dari delapan digit NPM |
| Rentang silinder | 0-199 | Sesuai simulasi 200 silinder |
| Alamat logika uji | 150 KB | Alamat yang diuji pada P1 |

## Contoh Konversi dari NPM

- Ukuran proses dihitung sebagai digit NPM terakhir dikali 50 KB.
- Digit `0` pada proses diperlakukan sebagai 10 sehingga menghasilkan ukuran 500 KB.
- Permintaan silinder dihitung sebagai digit NPM dikali 19.
- Jika digit permintaan adalah `0`, permintaan silinder menjadi 190.

## Contoh Output

Program menampilkan:

- Tabel alokasi First-Fit dan Best-Fit.
- Informasi Base Register, Limit Register, alamat logika, dan alamat fisik.
- Tabel langkah penjadwalan FCFS dan SSTF.
- Urutan pergerakan head dan total seek distance.
- Ringkasan algoritma yang lebih optimal untuk data dari NPM tersebut.

## Konsep yang Digunakan

- **Fragmentasi eksternal:** terjadi ketika memori tersedia tetapi tidak cukup sebagai satu blok untuk dialokasikan.
- **First-Fit:** memilih blok memori bebas pertama yang cukup besar untuk proses.
- **Best-Fit:** memilih blok memori bebas terkecil yang cukup besar untuk proses.
- **Base Register:** menyatakan alamat fisik awal blok memori.
- **Limit Register:** menyatakan batas maksimum alamat logika yang dapat diakses proses.
- **FCFS:** melayani permintaan disk sesuai urutan kedatangan.
- **SSTF:** melayani permintaan terdekat dari posisi head saat ini.
- **Seek Distance:** jarak perpindahan head antara silinder awal dan tujuan.

## Lisensi

Lisensi belum ditetapkan pada repositori ini.
EOF
SHA=$(gh api repos/fajrirrmdhn/ManajemenSumberDayaSistemOperasi/contents/README.md --jq '.sha')
CONTENT=$(base64 -w0 /tmp/README.generated.md)
gh api --method PUT repos/fajrirrmdhn/ManajemenSumberDayaSistemOperasi/contents/README.md -f message='docs: lengkapi README proyek' -f content="$CONTENT" -f sha="$SHA" -f branch=main --jq '{commit:.commit.sha, content:.content.path}'
