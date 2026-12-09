# tugas-akhir-alpro


## Sistem Pencatatan dan Pengelolaan Aktivitas Harian Mahasiswa

Program berbasis terminal bahasa C untuk mencatat jadwal dan aktivitas harian mahasiswa dari pagi hingga malam, menganalisis beban waktu dan distribusi prioritas, mengurutkan jadwal, serta mencari data secara cepat menggunakan *array of struct* dan fungsi-fungsi modular.

### 1. Identitas Penyusun
* **Nama Lengkap:** Hafizh Atha Zulyomi
* **Kelas:** MKB-1A
* **Program Studi:** Mekatronika dan Kecerdasan Buatan — UPI Kampus Purwakarta
* **Mata Kuliah:** Algoritma dan Pemrograman (Bahasa C)
* **Repositori:** `Tugas-Akhir-Alpro-c-HafizhAthaZulyomi`

---

### 2. Ringkasan Masalah, Solusi, dan Batasan
* **Masalah & Calon Pengguna:** Mahasiswa sering memiliki aktivitas padat dari pagi hingga malam (kuliah, praktikum, tugas, organisasi, hingga kegiatan pribadi) yang jika hanya dicatat secara acak menyulitkan pemantauan beban waktu dan skala prioritas harian.
* **Solusi:** Program terminal C yang menyediakan pencatatan aktivitas terstruktur, klasifikasi sesi waktu otomatis (`Pagi`, `Siang`, `Sore`, `Malam`), rekap total durasi dan ringkasan prioritas (`P1`, `P2`, `P3`), pengurutan jadwal, serta pencarian data.
* **Batasan Program:**
  * Kapasitas penyimpanan dalam satu sesi berjalan dibatasi `MAX_AKTIVITAS = 50` entri di memori (*array* statis), belum menggunakan penyimpanan berkas permanen (*file I/O*) maupun basis data.
  * Belum mendukung fitur ubah (*edit*) atau hapus (*delete*) aktivitas secara langsung saat program berjalan.

---

## Daftar Fitur & Pemetaan Konsep Pemrograman
Seluruh fungsi diimplementasikan secara modular di dalam berkas `src/main.c`:

* **Struktur Data (`struct` & `array`):**
  * `typedef struct Aktivitas` (`src/main.c`) menyimpan atribut `id`, `hari`, `sesi_waktu`, `jam_mulai` (`HHMM`), `durasi_menit`, `kategori`, `prioritas` (`1..3`), dan `judul`.
  * `Aktivitas daftar[MAX_AKTIVITAS]` (`src/main.c`) menyimpan kumpulan data aktivitas berkapasitas 50 entri (dengan 5 data simulasi awal melalui `inisialisasiDataContoh()`).
* **Input, Validasi, & Tampilan Data:**
  * `tambahAktivitas()` (`src/main.c`): Menambah aktivitas baru dengan validasi `ID` unik positif (`idSudahAda()`), validasi format jam (`jamValid()`), penentuan sesi waktu otomatis (`tentukanSesiWaktu()`), dan pembersihan *buffer* (`bersihkanBuffer()`).
  * `tampilkanSemuaAktivitas()` (`src/main.c`): Menampilkan seluruh data aktivitas tersimpan dalam format tabel di terminal.
* **Pengolahan Data:**
  * `olahRekapAktivitas()` (`src/main.c`): Menghitung total aktivitas, total durasi (menit dan jam), distribusi jumlah per tingkat prioritas (`P1`, `P2`, `P3`), rincian aktivitas dan durasi per sesi waktu (`Pagi`, `Siang`, `Sore`, `Malam`), serta daftar aktivitas prioritas tinggi (`P1`).
* **Pengurutan (*Sorting* — Selection Sort):**
  * `urutkanAktivitas()` dan `tukarAktivitas()` (`src/main.c`): Mengurutkan data secara menaik (*ascending*) berdasarkan `jam_mulai` atau tingkat `prioritas` menggunakan algoritma *selection sort* buatan sendiri.
* **Pencarian (*Searching* — Linear & Binary Search):**
  * `cariAktivitas()`, `cariLinear()`, `samaCaseInsensitive()`, dan `cariBinary()` (`src/main.c`): Mendukung *linear search* (*case-insensitive*) berdasarkan `kategori` atau `sesi_waktu`, serta *binary search* berdasarkan `id` (setelah data diurutkan menaik menurut `id`).

---

## Lingkungan Pengujian, Kompilasi, & Cara Menjalankan
* **Lingkungan:** Bahasa C (GCC / MinGW-w64 / MSYS2 di terminal Visual Studio Code / Windows)
* **Perintah Kompilasi:**
  ```bash
  gcc src/main.c -Wall -Wextra -o main

## Link Video Presentasi
https://www.instagram.com/reel/DgtEJKmSJFh/?hvrq=MXQ1aGl5N3VobWQ0Yg==
