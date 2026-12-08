# LAPORAN PROYEK AKHIR - Sistem Pencatatan dan Pengelolaan Aktivitas Harian Mahasiswa

## 1. Identitas Proyek & Ringkasan Masalah
- Judul             = Sistem Pencatatan dan Pengelolaan Aktivitas Harian Mahasiswa
- Mata Kuliah       = Algoritma & Pemrograman
- Penyusun          = Hafizh Atha Zulyomi
- Repositori        = Tugas-Akhir-Alpro-c-HafizhAthaZulyomi
- Latar Belakang    = Jadwal dan beban aktivitas mahasiswa dari pagi hingga malam sering berubah-ubah—meliputi perkuliahan, praktikum, pengerjaan tugas, kegiatan organisasi, serta aktivitas pribadi—sehingga sulit dipantau secara terstruktur bila hanya dicatat secara acak. Program berbasis terminal C ini dirancang untuk mencatat aktivitas harian, menganalisis distribusi durasi dan prioritas, mengurutkan jadwal, serta mencari data secara cepat menggunakan array of struct dan fungsi-fungsi modular.

## 2. Struktur Data & Arsitektur Program
Program menggunakan konstanta MAX_AKTIVITAS (kapasitas 50 data) dan tipe bentukan Aktivitas (typedef struct) yang memuat atribut id, hari, sesi_waktu, jam_mulai (format HHMM, 0..2359), durasi_menit, kategori, prioritas (1=Tinggi, 2=Sedang, 3=Rendah), dan judul.

### Fungsi Utilitas Input & Validasi:

- bersihkanBuffer() untuk membuang sisa karakter di stdin setelah scanf() agar tidak mengganggu input berikutnya.

- hapusNewLine() untuk menghapus karakter \n hasil pembacaan fgets().

- jamValid() untuk memastikan nilai HHMM berada pada rentang jam 00..23 dan menit 00..59.

- tentukanSesiWaktu() untuk mengelompokkan waktu secara otomatis menjadi Pagi (05:00–10:59), Siang (11:00–14:59), Sore (15:00–17:59), atau Malam (di luar rentang tersebut).

- idSudahAda() untuk mencegah duplikasi id saat menambah aktivitas baru.

- samaCaseInsensitive() untuk membandingkan string tanpa membedakan huruf kapital dan huruf kecil.

### Fungsi Management & Tampilan Data:

- inisialisasiDataContoh() untuk memuat 5 data simulasi awal dan menyelaraskan sesi_waktu dengan jam_mulai melalui tentukanSesiWaktu().

- tambahAktivitas() untuk memasukkan aktivitas baru dengan validasi input berulang serta penyimpanan ke array daftar.

- tampilkanSemuaAktivitas() untuk mencetak seluruh data aktivitas dalam format tabel terstruktur. 

### Fungsi Utama (main): 
Menginisialisasi array aktivitas dan menjalankan menu interaktif berulang (1 s.d. 5 dan 0 untuk keluar) hingga pengguna memilih keluar.

## 3. Kelebihan, Keterbatasan, & Rencana Pengembangan

### Kelebihan:
Berjalan ringan di terminal tanpa ketergantungan GUI atau basis data eksternal, memiliki validasi input yang menjaga kestabilan alur program, menerapkan algoritma sorting dan searching secara eksplisit, serta menyajikan rekap beban waktu dan prioritas yang informatif.

### Keterbatasan:
Data yang ditambah saat program berjalan masih tersimpan di memori selama sesi eksekusi berlangsung (belum menggunakan penyimpanan berkas permanen) dan belum menyediakan fitur ubah/hapus data secara langsung.

### Rencana Pengembangan:
Menambahkan fitur edit/hapus aktivitas berdasarkan id, penyimpanan/pemuatan data ke berkas teks (data/), serta penyaringan jadwal berdasarkan hari atau rentang durasi tertentu.

