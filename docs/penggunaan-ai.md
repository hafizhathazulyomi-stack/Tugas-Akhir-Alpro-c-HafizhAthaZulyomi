# Dokumentasi Penggunaan AI - Sistem Pencatatan dan Pengelolaan Aktivitas Harian Mahasiswa

## 1. Informasi Umum Penggunaan AI 
Penyusun: Hafizh Atha Zulyomi

- Proyek / Repositori: Sistem Aktivitas Harian Mahasiswa (Tugas-Akhir-Alpro-c-HafizhAthaZulyomi)

- Platform / Alat AI yang Digunakan: Gemini

- Tujuan Umum Penggunaan AI: Membantu menjelaskan konsep bahasa C tertentu (seperti typedef, akses anggota struct dengan operator titik, dan variabel sementara), memeriksa kesalahan sintaks/bug saat kompilasi, mengoreksi alur logika pada fitur tambahan, serta membantu menyusun draf awal dokumentasi proses, pseudocode, pengujian, dan laporan akhir. Struktur utama program, pemilihan tema sistem aktivitas harian mahasiswa, serta pengujian dan keputusan akhir tetap dilakukan dan dikendalikan oleh penyusun.

## 2. Rincian Interaksi Utama yang Berpengaruh

Interaksi 1: Pemahaman Konsep Dasar C & Perbaikan Awal Kode (tambahAktivitas, tampilkanSemuaAktivitas, main)

- Prompt / Pertanyaan: Meminta penjelasan mengenai typedef, fungsi variabel pil_kat dan akses baru.id pada struct Aktivitas, serta meminta perbaikan agar draf awal kode C dapat di-compile dan dijalankan.

- Ringkasan Keluaran AI: Menjelaskan kegunaan typedef struct, peran variabel sementara pil_kat untuk memilih kategori 1..5, fungsi baru.id sebagai identitas unik di dalam wadah struct Aktivitas, serta mengidentifikasi typo sintaks (#include <stdio-h>, int = i;, %pil_kat tanpa &, pemanggilan printf, dan kelengkapan main()).

- Bagian yang Diterima / Diubah / Ditolak: Menerima penjelasan konsep dan perbaikan typo sintaks serta struktur main() agar program bisa langsung dijalankan, lalu menyesuaikan penamaan terkait istilah data awal (JUMLAH_DATA_AWAL / inisialisasiDataAwal pada tahap awal sebelum diselaraskan kembali) sesuai preferensi pribadi.

- Cara Memeriksa Hasil: Mengompilasi program menggunakan compiler C dan menguji langsung menu tambah aktivitas serta tampilkan semua aktivitas di terminal.

Interaksi 2: Pemeriksaan Logika Rekap, Validasi, Pencarian, & Pseudocode

- Prompt / Pertanyaan: Meminta pemeriksaan kode program secara menyeluruh (termasuk saat muncul hasil rekap yang berbeda dengan ekspektasi dan saat meminta revisi pseudocode alur utama, sorting, serta searching).

- Ringkasan Keluaran AI: Menunjukkan bahwa ketidakcocokan jumlah sesi pada rekap awal berasal dari label sesi manual yang tidak sinkron dengan tentukanSesiWaktu() serta daftar P1 yang hanya menampilkan prioritas 1 (sementara data P2 tetap terhitung pada total), sekaligus mengusulkan pengecekan ID unik (idSudahAda()), pencocokan case-insensitive (samaCaseInsensitive()), ringkasan prioritas P1/P2/P3 di olahRekapAktivitas(), dan perapian pseudocode.

- Bagian yang Diterima / Diubah / Ditolak: Menerima penyelarasan sesi waktu otomatis pada data awal, pengecekan ID duplikat, pencocokan string case-insensitive, penambahan rekap P1/P2/P3, serta revisi pseudocode agar konsisten dengan src/main.c; mempertahankan desain inti program berbasis array of struct, selection sort, linear search, dan binary search buatan sendiri.

- Cara Memeriksa Hasil: Mengompilasi ulang src/main.c dan menjalankan pengujian langsung pada menu rekap, tambah data dengan ID kembar, sorting berdasarkan jam mulai dan prioritas, serta linear search dan binary search.

Interaksi 3: Penyusunan Draf Dokumentasi

- Prompt / Pertanyaan: Saya meminta bantuan menyusun narasi catatan progres pengerjaan, revisi pseudocode, draf skenario pengujian, draf laporan proyek, dan dokumentasi penggunaan AI.

- Ringkasan Keluaran AI: Menghasilkan draf narasi kronologis pengerjaan, pseudocode terstruktur, tabel skenario uji (TC-01 s.d. TC-08), kerangka laporan proyek akhir, dan catatan penggunaan AI yang merangkum peran serta batas bantuan AI.

- Bagian yang Diterima / Diubah / Ditolak: Saya menerima draf awal sebagai kerangka tulisan, kemudian menyunting dan melengkapi bagian status uji, bukti output terminal aktual, serta detail pengerjaan mandiri sebelum dimasukkan ke berkas akhir.

- Cara Memeriksa Hasil: Saya membaca ulang setiap berkas .md bersama kode di src/main.c untuk memastikan tidak ada perbedaan nama fungsi, alur menu, atau hasil uji yang tidak sesuai dengan eksekusi nyata.

## 3. Batasan & Pertanggungjawaban
AI digunakan sebagai alat bantu belajar, debugging, dan perapihan draf dokumentasi, bukan pengganti pemahaman terhadap kode dan algoritma yang dikumpulkan. Seluruh kode akhir di src/main.c diperiksa dan diuji langsung oleh penyusun agar dapat dijelaskan secara mandiri saat presentasi maupun tanya jawab.