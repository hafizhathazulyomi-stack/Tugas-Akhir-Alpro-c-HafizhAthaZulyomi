# Pengujian Program - Sistem Pencatatan dan Pengelolaan Aktivitas Harian Mahasiswa

- Bahasa & Standar: C
- Compiler & Perintah Kompilasi: gcc src/main.c -Wall -Wextra -o main
- Eksekusi Program: ./main
- Kapasitas Data & Data Awal: MAX_AKTIVITAS = 50, dengan 5 data simulasi awal (ID 1 s.d. 5: Matematika Teknik, Elektronika, Algoritma dan Pemrograman, PAI dan Pendidikan Pancasila, dan Rangkaian Listrik)

# Daftar Skenario Pengujian

## 1. ID Uji, Fitur / Fungsi Diuji, Input / Langkah Pengujian, Hasil yang Diharapkan, Status
- TC-01, "Inisialisasi Data Awal & Menu Utama (main, inisialisasiDataContoh)", "Jalankan program, lalu pilih menu 2 (Tampilkan Semua Aktivitas)", "5 data simulasi awal tampil rapi dalam tabel dengan sesi waktu sesuai jam_mulai (1300 -> Siang, 750 -> Pagi)", [LULUS]

- TC-02, "Tambah Aktivitas Valid (tambahAktivitas, tentukanSesiWaktu)", "Pilih menu 1, isi ID = 6, Hari = Senin, Jam Mulai = 18 atau 0018 / 1930, Durasi = 60, Kategori = 4 (Organisasi), Prioritas = 2, Judul = rapat divisi konsumlog", "Data tersimpan ke array, jumlah bertambah menjadi 6, sesi otomatis terisi (Malam untuk 18 / 0018 / 1930), dan tampil pesan [OK]", [LULUS]

- TC-03, "Validasi Input Tidak Valid & ID Duplikat (bersihkanBuffer, jamValid, idSudahAda)", "Masukkan huruf saat diminta ID atau Jam, coba ID yang sudah ada (misal 1), coba jam 1275 atau 2400, coba durasi 0 atau -10, atau kosongkan judul (Enter saja)", "Program menolak input tidak valid, membersihkan buffer tanpa macet, menampilkan pesan peringatan [!], dan meminta input ulang hingga valid", [LULUS]

- TC-04, Rekap & Analisis Beban Waktu (olahRekapAktivitas),Pilih menu 3 setelah ada 6 aktivitas (5 P1 dan 1 P2 berdurasi 60 menit), "Menampilkan total aktivitas (6), total durasi (960 menit (16.00 jam)), ringkasan prioritas (P1=5, P2=1, P3=0), rincian per sesi (Pagi, Siang, Sore, Malam), serta daftar aktivitas P1", [LULUS]

- TC-05, "Pengurutan Data (urutkanAktivitas, tukarAktivitas)", "Pilih menu 4, uji opsi 1 (Jam mulai menaik) lalu uji lagi opsi 2 (Prioritas 1 sampai 3)", Data terurut sesuai pilihan dengan algoritma selection sort buatan sendiri dan langsung ditampilkan dalam tabel, [LULUS]

- TC-06, "Pencarian Linear Search (cariAktivitas, cariLinear, samaCaseInsensitive)", "Pilih menu 5 -> 1, cari kategori ""kuliah"" (huruf kecil) dan sesi ""Pagi"", lalu coba kata kunci yang tidak ada seperti ""Olahraga""", Data yang cocok ditemukan walau penulisan huruf besar/kecil berbeda; jika tidak ada tampil pesan [!] Data tidak ditemukan, [LULUS]

- TC-07, "Pencarian Binary Search (cariAktivitas, cariBinary)", "Pilih menu 5 -> 2, cari ID yang ada (misal 3 atau 6), lalu uji ID yang tidak ada (misal 99)", "Data diurutkan menurut ID terlebih dahulu lalu dicari dengan binary search; jika ketemu tampil detailnya, jika tidak tampil pesan tidak ditemukan", [LULUS]

- TC-08, Keluar dari Program (main), Pilih menu 0, Menampilkan pesan keluar dan program berhenti dengan kode keluar 0, [LULUS]

## 2. Catatan Temuan & Perbaikan 
- Ketidaksesuaian Sesi Waktu pada Data Awal: Sempat ditemukan label sesi waktu pada data awal yang tidak sesuai dengan jam_mulai, sehingga rekap sesi tidak sinkron. Diperbaiki dengan memanggil tentukanSesiWaktu(contoh[i].jam_mulai, contoh[i].sesi_waktu) saat inisialisasi.

- Ringkasan Prioritas pada Rekap: Aktivitas berprioritas P2 sudah masuk dalam total aktivitas dan total durasi, namun tidak muncul pada daftar khusus prioritas tinggi (P1). Ditambahkan penghitung P1, P2, dan P3 di olahRekapAktivitas() agar distribusi prioritas terlihat jelas.

- Validasi ID Unik & Pencarian Case-Insensitive: Ditambahkan fungsi idSudahAda() agar ID tidak ganda dan samaCaseInsensitive() pada cariLinear() agar pencarian kategori/sesi tetap bekerja meski pengguna mengetik dengan huruf kecil/kapital berbeda.