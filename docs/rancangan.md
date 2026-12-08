# Rancangan dan Progres Program
**Judul Proyek:** Sistem Pencatatan dan Pengelolaan Aktivitas Harian Mahasiswa dengan Berbasis Terminal C

## 1. Rancangan Struktur Data (`Struct`)
Program menggunakan `array of struct` dengan kapasitas maksimum `MAX_AKTIVITAS = 50` (melebihi syarat minimal 20 data) dan 5 data simulasi awal.

```c
#define MAX_AKTIVITAS 50

typedef struct {
    int id;                 // Nomor unik aktivitas (misal: 1, 2, 3, ...)
    char hari[15];          // Nama hari atau tanggal (misal: "senin", "kamis")
    char sesi_waktu[12];    // "Pagi", "Siang", "Sore", "Malam" (otomatis dari jam)
    int jam_mulai;          // Format interger HHMM (misal: 730 untuk 07:30, 1900 untuk 19:00)
    int durasi_menit;       // Lama aktivitas dalam menit (> 0)
    char kategori[20];      // "Kuliah", "Praktikum", "Tugas", "Organisasi", "Pribadi"
    int prioritas;          // 1 = Tinggi, 2 = Sedang, 3 = Rendah
    char judul[50];         // Nama atau deskripsi singkat 
} aktivitas;
```

## 2. Pembagian Fungsi:
- `inisialisasiDataContoh()` = Mengisi data contoh awal ke dalam array ketika program dijalankan.
- tentukanSesiWaktu() = Mengonversi input jam_mulai (HHMM) menjadi label sesi otomatis: Pagi(0500-1059), Siang(1100-1459), Sore(1500-1759), atau Malam(1800-0459).
- `tambahAktivitas()` = Menerimma input pengguna, divalidasi kapasitas array, format jam (0000-2359 dengan menit < 60), durasi(> 0), serta pemilihan kategori dan prioritas.
- `tampilkanSemuaAktivitas()` = Menampilkan seluruh isi array dalam bentuk tabel rapi di terminal; memberi peringatan jika data yang kosong.
- `olahRekapAktivitas()` = mengolah data bermakna: menghitung total aktivitas, durasi, distribusi durasi per sesi waktu, dan daftar aktivitas yang berprioritas tinggi.
- `urutkanAktivitas()` = mengimplementasikan algoritma Selection Sort buatan dengan 2 opsi: urut berdasarkan jam_mulai (menaik, pagi ke malam) atau berdasarkan prioritas (1 ke 3).
- `cariAktivitas()` = mengimplementasikan algoritma Linear Search (berdasarkan kategori / sesi_waktu) dan Binary Search (berdasarkan id setelah array diurutkan menurut id).

## 3. Alur Utama dan Algoritma (*Pseudocode*)
### Alur Utama (main):

MULAI
    Deklarasi array daftar[50] bertipe Aktivitas (diinisialisasi nol)
    jumlah <- 0
    pilihan <- -1
    Panggil inisialisasiDataContoh(daftar, &jumlah)
    ULANGI
        Tampilkan Menu:
            1. Tambah Aktivitas
            2. Tampilkan Semua Aktivitas
            3. Rekap & Analisis Beban Waktu (Pengolahan Data)
            4. Urutkan Aktivitas (Sorting)
            5. Cari Aktivitas (Searching)
            0. Keluar
        Baca pilihan dan bersihkan buffer input
        PILIH pilihan:
            KASUS 1: tambahAktivitas(daftar, &jumlah)
            KASUS 2: tampilkanSemuaAktivitas(daftar, jumlah)
            KASUS 3: olahRekapAktivitas(daftar, jumlah)
            KASUS 4: urutkanAktivitas(daftar, jumlah)
            KASUS 5: cariAktivitas(daftar, jumlah)
            KASUS 0: Tampilkan pesan keluar
            LAINNYA: Tampilkan pesan "[!] Pilihan menu tidak valid."
    SAMPAI pilihan == 0
    Kembalikan 0
SELESAI

### Algoritma Sorting (berdasarkan Jam Mulai/Prioritas):

PROSEDUR urutkanAktivitas(daftar, jumlah, mode)
    JIKA jumlah <= 1 MAKA
        KEMBALI
    AKHIR JIKA

    UNTUK i = 0 SAMPAI jumlah - 2 LAKUKAN
        idx_terpilih = i
        UNTUK j = i + 1 SAMPAI jumlah - 1 LAKUKAN
            JIKA mode == 1 DAN daftar[j].jam_mulai < daftar[idx_terpilih].jam_mulai MAKA
                idx_terpilih = j
            AKHIR JIKA
            JIKA mode == 2 DAN daftar[j].prioritas < daftar[idx_terpilih].prioritas MAKA
                idx_terpilih = j
            AKHIR JIKA
        AKHIR UNTUK

        JIKA idx_terpilih != i MAKA
            Tukar daftar[i] dengan daftar[idx_terpilih]
        AKHIR JIKA
    AKHIR UNTUK
AKHIR PROSEDUR

### Algoritma Searching(Linear Search dan Binary Search):

PROSEDUR cariLinear(daftar, jumlah, mode, target)
    ketemu = SALAH
    UNTUK i = 0 SAMPAI jumlah - 1 LAKUKAN
        JIKA mode == 1 MAKA
            nilai = daftar[i].kategori
        LAINNYA
            nilai = daftar[i].sesi_waktu
        AKHIR JIKA

        JIKA samaCaseInsensitive(nilai, target) == BENAR MAKA
            Cetak baris data daftar[i]
            ketemu = BENAR
        AKHIR JIKA
    AKHIR UNTUK

    JIKA ketemu == SALAH MAKA
        Cetak "[!] Data tidak ditemukan."
    AKHIR JIKA
AKHIR PROSEDUR

PROSEDUR cariBinary(daftar, jumlah, target_id)
    Urutkan daftar menaik berdasarkan id terlebih dahulu
    kiri = 0
    kanan = jumlah - 1

    SELAMA kiri <= kanan LAKUKAN
        tengah = kiri + ((kanan - kiri) DIV 2)
        JIKA daftar[tengah].id == target_id MAKA
            Cetak data daftar[tengah]
            KEMBALI
        AKHIR JIKA

        JIKA daftar[tengah].id < target_id MAKA
            kiri = tengah + 1
        LAINNYA
            kanan = tengah - 1
        AKHIR JIKA
    AKHIR SELAMA

    Cetak "[!] Data dengan ID target tidak ditemukan."
AKHIR PROSEDUR

## 4. Progres Awal, Kendala, dan Upaya Perbaikan
Untuk Progres saat ini struktur data Aktivitas, kerangka menu, input dengan validasi dasar, serta fungsi tampilan tabel sudah dirancang dan siap diuji.
Mengenai kendala yang saya temui disaat saya masih ada kekeliruan dalam menginput variabel dan masih perlu bimbingan dari ai untuk mengawal program awal