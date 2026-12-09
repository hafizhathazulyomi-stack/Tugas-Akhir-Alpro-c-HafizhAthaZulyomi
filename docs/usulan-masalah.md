# Usulan Masalah Tugas Akhir
**Judul Proyek:** Sistem Pencatatan dan Pengelolaan Aktivitas Harian Mahasiswa

## 1. Konteks dan Pengguna
Masalah ini terjadi di kelangan mahasiswa, khusus nya mahasiswa tahun pertama atau yang baru masuk dunia perkuliahan

## 2. Masalah dan Cara Penanganan Saat Ini
jadwal kegiatan/agenda perkuliahan mahasiswa selalu berubah-ubah setiap hari seiring berjalannya waktu. Selama ini, mahasiswa hanya melakukan pencatatan secara terpisah menggunakan catatan di hp atau ingatan saja, sehingga:
- Sulit untuk melihat urutan aktivitas harian secara utuh dari pagi hingga malam ketika adanya perubahan mendadak
- Tidak terlihat pembagian beban waktu (berapa jam habis untuk kuliah, tugas, atau kegiatan lain), serta sesi waktu mana yg sangat padat.
- Kebanyakan agenda penting sering terlewat ataupun tertumpuk di malam hari sehingga mahasiswa selalu begadang dan kurangnya waktu untuk istirahat.

## 3. Bukti Tahap *Empathize* (Catatan Pengamatan & Pengalaman)
Dari pengalaman dan pengamatan saya, sebagian mahasiswa masih susah dengan managemant waktu antara kuliah, tugas, dan juga organisasi. Saya juga menyadari bahwasanya saya masih kurang dalam membagi waktu apalagi sebagai asli purwakarta, yang dimana saya masih tinggal serumah dengan orang tua sehingga saya harus extra dalam membagi waktu untuk keluarga, kuliah, serta organisasi.

## 4. Solusi dan Manfaat Program
Program berbasis terminal bahasa C ini dirancang sebagai pengelola segala aktivitas harian mahasiswa dari pagi hingga malam(Kapasitas minimal 20 aktivitas dengan 5 data awal sebagai simulasi). Program ini membantu pengguna:
- Mencatat dan menampilkan daftar aktivitas lengkap dengan waktu mulai, durasi, sesi waktu(*pagi*, *siang*, *sore*, *malam*), kategori, dan tingkat prioritas.
- **Pengolahan data:** Menghitung rekap jumlah aktivitas dan total durasi waktu(menit/jam) per sesi dan per kategori, serta menampilkan. ringkasan dari setiap aktivitas dengan prioritas tertinggi. 
- **Manfaat utama:** Membantu mahasiswa menata waktu dan jadwal yang berubah-ubah agar tetap terarah dan dan mengetahui setiap beban waktu nya sepanjang hari.

## 5. Batasan Program
Agar ruang lingkup tetap realistis untuk aplikasi terminal C murni:
- Program berjalan secara luring(*offline*) di terminal tanpa GUI, internet, notifikasi otomatis, maupun basis data eksternal.
- Pengelolaan difokuskan dalam satu daftar aktivitas aktif dengan kapasitas penyimmpanan array yang ditentukan (misalnya maksimal 50 data, minimal 20 data sesuai ketentuan).
- Tidak menangani sinkronisasi kalender daring atau pembagian jadwal multi-perngguna.

## 6. Rencana Struktur Data, *Sorting*, dan *Searching*
- **Rancangan Data ('array of struct'):** Setiap aktivitas memiliki atribut `id`, `hari`, `sesi_waktu`(*pagi/siang/sore/malam*), `jam_mulai`(format interger `HHMM`), `durasi_menit`, `kategori`, `prioritas`(tas` (`1` = Tinggi, `2` = Sedang, `3` = Rendah), dan  `judul`.
- **Rencana *Sorting*:** Mengimplementasikan algoritma pengurutan sendiri (*Selection Sort* / *Bubble Sort*) untuk mengurutkkan aktivitas berdasarkan **jam mulai** atau berdasarkann **tingkat prioritas**.
- **Rencana *Searching*:** Mengimplementasikan algoritma pencarian sendiri (*Linear Search*) untuk mencari aktivitas berdasarkan **kategori** atau **sesi waktu** tertentu, serta opsi pencarian berdasarkan **ID/jam mulai** menggunakan *Binary Search* setelah data diurutkan sesuai kunci yang sama. 
