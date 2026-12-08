# 1. Pengerjaan Tahap 1 (tanggal 02-12-2026)
pencapaian progres:  Mempelajari kriteria tugas akhir Algoritma dan Pemrograman C, menetapkan fokus proyek ke pencatatan aktivitas harian mahasiswa dari pagi hingga malam dengan jadwal yang berubah-ubah, merancang struct berkapasitas MAX_AKTIVITAS (50 entri) beserta atribut (id, hari, sesi_waktu, jam_mulai, durasi_menit, kategori, prioritas, judul), serta menyiapkan repositori GitHub publik Tugas-Akhir-Alpro-c-HafizhAthaZulyomi lengkap dengan .gitignore, README.md, docs/usulan-masalah.md, src/main.c, dan data/contoh-data.txt.

Keputusan dan kendala: Sempat mempertimbangkan konsep catatan pengeluaran pokok dan jajan bulanan, lalu memutuskan beralih ke pencatatan aktivitas pagi–malam yang dinamis agar lebih sesuai dengan variasi jadwal harian mahasiswa. Pada tahap rancangan juga diputuskan untuk memisahkan penjelasan struktur/alur program dan rincian fungsi agar dokumentasi lebih runtut.

Perbaikan yang dibuat: Mengunci struktur data Aktivitas dan tata letak folder proyek (src/, docs/, data/) sebagai acuan pengembangan kode dan dokumentasi.

# 2. Pengerjaan Tahap 2 (tanggal 03-12-2026)
pencapaian progres: Menyusun draf docs/usulan-masalah.md dan docs/rancangan.md (mencakup pembagian fungsi, pseudocode alur utama serta algoritma sorting dan searching), kemudian mulai menyusun kode C Tahap 1 (bersihkanBuffer, hapusNewLine, jamValid, tentukanSesiWaktu, inisialisasiDataAwal, tambahAktivitas, dan tampilkanSemuaAktivitas).

Keputusan dan kendala: Menentukan format waktu HHMM agar sesi waktu (Pagi, Siang, Sore, Malam) dapat ditentukan otomatis serta memudahkan pengurutan kronologis. Kendala teknis muncul pada input buffer sisa scanf("%d") yang berpotensi melewati fgets() saat membaca judul aktivitas bersepasi, serta kemungkinan input menit yang tidak valid (seperti 1275).

Perbaikan yang dibuat: Menambahkan pembersih buffer (bersihkanBuffer()), penghapus karakter newline (hapusNewLine()), dan validasi rentang jam/menit (jamValid()) sebelum data disimpan ke array.

# 3. Pengerjaan Tahap 3 (tanggal 04-12-2026)
- Pencapaian progres: Memeriksa dan menjalankan uji coba kode Tahap 1 di lingkungan C, sekaligus memperbaiki beberapa kesalahan penulisan kode dan menambahkan fungsi main() dengan menu berulang (1. Tambah Aktivitas, 2. Tampilkan Semua Aktivitas, 0. Keluar).

- Keputusan dan kendala: Saat menguji compile, ditemukan beberapa typo dan tanda baca yang menghambat kompilasi—seperti #include <stdio-h>, int = i;, %pil_kat tanpa &, pemanggilan printf yang keliru, serta belum adanya fungsi main(). Selain itu, istilah "contoh" pada penamaan data awal/fungsi dirapikan agar lebih konsisten dengan istilah data simulasi/awal program.

- Perbaikan yang dibuat: Memperbaiki seluruh typo sintaks, melengkapi main() agar menu tambah dan tampil dapat diuji langsung, dan mengganti penamaan terkait "contoh" menjadi istilah data awal (JUMLAH_DATA_AWAL, inisialisasiDataAwal, data_awal).

# 4. Pengerjaan Tahap 4 (tanggal 06-12-2026)
- Pencapaian progres: Menyelesaikan seluruh fitur inti program src/main.c berbasis terminal C mencakup penambahan aktivitas harian (tambahAktivitas()), tampilan tabel jadwal (tampilkanSemuaAktivitas()), rekap dan analisis beban waktu (olahRekapAktivitas()), pengurutan dengan selection sort buatan sendiri (urutkanAktivitas()), serta pencarian menggunakan linear search dan binary search buatan sendiri (cariAktivitas()), lengkap dengan menu berulang di main() hingga program selesai diimplementasikan dan diuji.

- Keputusan dan kendala: Saat menguji hasil rekap dan penambahan data, ditemukan ketidaksesuaian label sesi waktu pada data simulasi awal (jam_mulai 750 yang sempat tertulis "Sore"/"Malam"), potensi duplikasi ID saat menambah aktivitas baru, pencarian kategori/sesi yang belum toleran terhadap perbedaan huruf besar/kecil, serta tampilan rekap awal yang belum merinci jumlah per tingkat prioritas (P1, P2, P3) sehingga aktivitas P2 tidak tampak pada daftar khusus prioritas tinggi (P1).

- Perbaikan yang dibuat: Menyelaraskan penentuan sesi waktu secara otomatis lewat tentukanSesiWaktu() pada data awal, menambahkan pengecekan ID unik (idSudahAda()), menerapkan pencocokan string case-insensitive pada cariLinear(), dan menambahkan rekap jumlah aktivitas per tingkat prioritas (P1, P2, P3) di olahRekapAktivitas() sehingga seluruh fitur program berjalan konsisten dan siap digunakan.

## Kode Non-Final

#include <stdio.h>
#include <string.h>

#define MAX_AKTIVITAS 50
#define JUMLAH_CONTOH 5

typedef struct {
    int id;
    char hari[15];
    char sesi_waktu[12];
    int jam_mulai;
    int durasi_menit;
    char kategori[20];
    int prioritas;
    char judul[50];
} Aktivitas;

void bersihkanBuffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
    }
}

void hapusNewLine(char *teks) {
    size_t panjang = strlen(teks);
    if (panjang > 0 && teks[panjang - 1] == '\n') {
        teks[panjang - 1] = '\0';
    }
}

int jamValid(int jam_hhmm) {
    if (jam_hhmm < 0 || jam_hhmm > 2359) {
        return 0;
    }

    int jam = jam_hhmm / 100;
    int menit = jam_hhmm % 100;
    return jam <= 23 && menit <= 59;
}

void tentukanSesiWaktu(int jam_hhmm, char *out_sesi) {
    int jam = jam_hhmm / 100;
    if (jam >= 5 && jam <= 10) {
        strcpy(out_sesi, "Pagi");
    } else if (jam >= 11 && jam <= 14) {
        strcpy(out_sesi, "Siang");
    } else if (jam >= 15 && jam <= 17) {
        strcpy(out_sesi, "Sore");
    } else {
        strcpy(out_sesi, "Malam");
    }
}

void inisialisasiDataContoh(Aktivitas daftar[], int *jumlah) {
    Aktivitas contoh[JUMLAH_CONTOH] = {
        {1, "Senin",  "Siang", 1300, 180, "Kuliah", 1, "Matematika Teknik"},
        {2, "Selasa", "Siang", 1300, 180, "Kuliah", 1, "Elektronika"},
        {3, "Rabu",   "Sore",  750,  180, "Kuliah", 1, "Algoritma dan Pemrograman"},
        {4, "Kamis",  "Malam", 750,  180, "Kuliah", 1, "PAI dan Pendidikan Pancasila"},
        {5, "Jumat",  "Pagi",  750,  180, "Kuliah", 1, "Rangkaian Listrik"}
    };

    for (int i = 0; i < JUMLAH_CONTOH && *jumlah < MAX_AKTIVITAS; i++) {
        daftar[*jumlah] = contoh[i];
        (*jumlah)++;
    }
}

void tambahAktivitas(Aktivitas daftar[], int *jumlah) {
    if (*jumlah >= MAX_AKTIVITAS) {
        printf("\n[!] Kapasitas penuh! Maksimal %d aktivitas.\n", MAX_AKTIVITAS);
        return;
    }

    Aktivitas baru;
    memset(&baru, 0, sizeof(baru));
    int pil_kat = 0;

    printf("\n--- TAMBAH AKTIVITAS HARIAN ---\n");

    do {
        printf("ID Aktivitas (angka positif): ");
        if (scanf("%d", &baru.id) != 1 || baru.id <= 0) {
            printf("[!] ID harus berupa angka positif.\n");
            baru.id = -1;
        }
        bersihkanBuffer();
    } while (baru.id <= 0);

    do {
        printf("Hari / Tanggal (misal: Senin atau 2026-12-03): ");
        fgets(baru.hari, sizeof(baru.hari), stdin);
        hapusNewLine(baru.hari);
        if (strlen(baru.hari) == 0) {
            printf("[!] Hari/tanggal tidak boleh kosong.\n");
        }
    } while (strlen(baru.hari) == 0);

    do {
        printf("Jam Mulai format HHMM (misal: 730 untuk 07:30, 1900 untuk 19:00): ");
        if (scanf("%d", &baru.jam_mulai) != 1 || !jamValid(baru.jam_mulai)) {
            printf("[!] Jam tidak valid! Gunakan format 0..2359 dengan menit 00..59.\n");
            baru.jam_mulai = -1;
        }
        bersihkanBuffer();
    } while (!jamValid(baru.jam_mulai));

    tentukanSesiWaktu(baru.jam_mulai, baru.sesi_waktu);

    do {
        printf("Durasi (menit, > 0): ");
        if (scanf("%d", &baru.durasi_menit) != 1 || baru.durasi_menit <= 0) {
            printf("[!] Durasi harus berupa angka lebih dari 0.\n");
            baru.durasi_menit = 0;
        }
        bersihkanBuffer();
    } while (baru.durasi_menit <= 0);

    do {
        printf("Kategori (1=Kuliah, 2=Praktikum, 3=Tugas, 4=Organisasi, 5=Pribadi): ");
        if (scanf("%d", &pil_kat) != 1 || pil_kat < 1 || pil_kat > 5) {
            printf("[!] Pilihan kategori tidak valid (1-5).\n");
            pil_kat = 0;
        }
        bersihkanBuffer();
    } while (pil_kat < 1 || pil_kat > 5);

    if (pil_kat == 1) strcpy(baru.kategori, "Kuliah");
    else if (pil_kat == 2) strcpy(baru.kategori, "Praktikum");
    else if (pil_kat == 3) strcpy(baru.kategori, "Tugas");
    else if (pil_kat == 4) strcpy(baru.kategori, "Organisasi");
    else strcpy(baru.kategori, "Pribadi");

    do {
        printf("Prioritas (1=Tinggi, 2=Sedang, 3=Rendah): ");
        if (scanf("%d", &baru.prioritas) != 1 || baru.prioritas < 1 || baru.prioritas > 3) {
            printf("[!] Prioritas harus 1, 2, atau 3.\n");
            baru.prioritas = 0;
        }
        bersihkanBuffer();
    } while (baru.prioritas < 1 || baru.prioritas > 3);

    do {
        printf("Judul / Keterangan Aktivitas: ");
        fgets(baru.judul, sizeof(baru.judul), stdin);
        hapusNewLine(baru.judul);
        if (strlen(baru.judul) == 0) {
            printf("[!] Judul aktivitas tidak boleh kosong.\n");
        }
    } while (strlen(baru.judul) == 0);

    daftar[*jumlah] = baru;
    (*jumlah)++;
    printf("[OK] Aktivitas berhasil ditambahkan (Sesi: %s).\n", baru.sesi_waktu);
}

void tampilkanSemuaAktivitas(const Aktivitas daftar[], int jumlah) {
    if (jumlah == 0) {
        printf("\n[!] Belum ada data aktivitas tersimpan.\n");
        return;
    }

    printf("\n==========================================================================================\n");
    printf("%-4s | %-10s | %-6s | %-5s | %-7s | %-10s | %-3s | %-25s\n",
           "ID", "Hari/Tgl", "Sesi", "Jam", "Durasi", "Kategori", "Pri", "Judul Aktivitas");
    printf("==========================================================================================\n");

    for (int i = 0; i < jumlah; i++) {
        int jam = daftar[i].jam_mulai / 100;
        int menit = daftar[i].jam_mulai % 100;
        printf("%-4d | %-10s | %-6s | %02d:%02d | %4d mnt | %-10s | P%-2d | %-25s\n",
               daftar[i].id, daftar[i].hari, daftar[i].sesi_waktu, jam, menit,
               daftar[i].durasi_menit, daftar[i].kategori, daftar[i].prioritas, daftar[i].judul);
    }
    printf("==========================================================================================\n");
}

int main(void) {
    Aktivitas daftar[MAX_AKTIVITAS];
    memset(&daftar, 0, sizeof(daftar));
    int jumlah = 0;
    int pilihan;

    inisialisasiDataContoh(daftar, &jumlah);

    do {
        printf("\n=== MENU AKTIVITAS HARIAN MAHASISWA ===\n");
        printf("1. Tambah Aktivitas\n");
        printf("2. Tampilkan Semua Aktivitas\n");
        printf("0. Keluar\n");
        printf("Pilihan: ");

        if (scanf("%d", &pilihan) != 1) {
            pilihan = -1;
        }
        bersihkanBuffer();

        switch (pilihan) {
            case 1:
                tambahAktivitas(daftar, &jumlah);
                break;
            case 2:
                tampilkanSemuaAktivitas(daftar, jumlah);
                break;
            case 0:
                printf("\nKeluar dari program.\n");
                break;
            default:
                printf("\n[!] Pilihan menu tidak valid.\n");
        }
    } while (pilihan != 0);

    return 0;
}

pada kode program pertama yang saya buat masih belum ada fitur seperti rekap & analisis beban waktu, pengurutan/Sorting, dan pencarian/Searching.