#include <stdio.h>
#include <string.h>
#include <ctype.h>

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

int samaCaseInsensitive(const char *a, const char *b) {
    while (*a != '\0' && *b != '\0') {
        if (tolower((unsigned char)*a) != tolower((unsigned char)*b)) {
            return 0;
        }
        a++;
        b++;
    }
    return *a == '\0' && *b == '\0';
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

int idSudahAda(const Aktivitas daftar[], int jumlah, int id_cek) {
    for (int i = 0; i < jumlah; i++) {
        if (daftar[i].id == id_cek) {
            return 1;
        }
    }
    return 0;
}

void inisialisasiDataContoh(Aktivitas daftar[], int *jumlah) {
    Aktivitas contoh[JUMLAH_CONTOH] = {
        {1, "Senin",  "Siang", 1300, 180, "Kuliah", 1, "Matematika Teknik"},
        {2, "Selasa", "Siang", 1300, 180, "Kuliah", 1, "Elektronika"},
        {3, "Rabu",   "Pagi",  750,  180, "Kuliah", 1, "Algoritma dan Pemrograman"},
        {4, "Kamis",  "Pagi",  750,  180, "Kuliah", 1, "PAI dan Pendidikan Pancasila"},
        {5, "Jumat",  "Pagi",  750,  180, "Kuliah", 1, "Rangkaian Listrik"}
    };

    for (int i = 0; i < JUMLAH_CONTOH && *jumlah < MAX_AKTIVITAS; i++) {
        tentukanSesiWaktu(contoh[i].jam_mulai, contoh[i].sesi_waktu);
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
        } else if (idSudahAda(daftar, *jumlah, baru.id)) {
            printf("[!] ID %d sudah digunakan. Masukkan ID lain.\n", baru.id);
            baru.id = -1;
        }
        bersihkanBuffer();
    } while (baru.id <= 0);

    do {
        printf("Hari / Tanggal (misal: Senin atau 2026-12-07): ");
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

void olahRekapAktivitas(const Aktivitas daftar[], int jumlah) {
    if (jumlah == 0) {
        printf("\n[!] Belum ada data untuk direkap.\n");
        return;
    }

    int total_menit = 0;
    int durasi_sesi[4] = {0, 0, 0, 0};
    int jumlah_sesi[4] = {0, 0, 0, 0};
    int jumlah_pri[3] = {0, 0, 0}; /* indeks 0=P1, 1=P2, 2=P3 */

    for (int i = 0; i < jumlah; i++) {
        int indeks = 3;
        if (strcmp(daftar[i].sesi_waktu, "Pagi") == 0) indeks = 0;
        else if (strcmp(daftar[i].sesi_waktu, "Siang") == 0) indeks = 1;
        else if (strcmp(daftar[i].sesi_waktu, "Sore") == 0) indeks = 2;

        total_menit += daftar[i].durasi_menit;
        durasi_sesi[indeks] += daftar[i].durasi_menit;
        jumlah_sesi[indeks]++;

        if (daftar[i].prioritas >= 1 && daftar[i].prioritas <= 3) {
            jumlah_pri[daftar[i].prioritas - 1]++;
        }
    }

    printf("\n--- REKAP & ANALISIS BEBAN WAKTU ---\n");
    printf("Total aktivitas : %d\n", jumlah);
    printf("Total durasi    : %d menit (%.2f jam)\n", total_menit, total_menit / 60.0);
    printf("Prioritas       : P1=%d, P2=%d, P3=%d\n",
           jumlah_pri[0], jumlah_pri[1], jumlah_pri[2]);
    printf("Pagi  : %d aktivitas, %d menit\n", jumlah_sesi[0], durasi_sesi[0]);
    printf("Siang : %d aktivitas, %d menit\n", jumlah_sesi[1], durasi_sesi[1]);
    printf("Sore  : %d aktivitas, %d menit\n", jumlah_sesi[2], durasi_sesi[2]);
    printf("Malam : %d aktivitas, %d menit\n", jumlah_sesi[3], durasi_sesi[3]);

    printf("\nAktivitas prioritas tinggi (P1):\n");
    int ada = 0;
    for (int i = 0; i < jumlah; i++) {
        if (daftar[i].prioritas == 1) {
            printf("- [ID %d] %s | %s | %d menit\n",
                   daftar[i].id, daftar[i].judul, daftar[i].hari, daftar[i].durasi_menit);
            ada = 1;
        }
    }
    if (!ada) {
        printf("- Tidak ada aktivitas prioritas tinggi.\n");
    }
}

void tukarAktivitas(Aktivitas *a, Aktivitas *b) {
    Aktivitas temp = *a;
    *a = *b;
    *b = temp;
}

void urutkanAktivitas(Aktivitas daftar[], int jumlah) {
    if (jumlah == 0) {
        printf("\n[!] Belum ada data untuk diurutkan.\n");
        return;
    }

    printf("\nUrutkan berdasarkan:\n");
    printf("1. Jam mulai (menaik)\n");
    printf("2. Prioritas (1 sampai 3)\n");
    printf("Pilihan: ");

    int mode;
    if (scanf("%d", &mode) != 1) {
        mode = 0;
    }
    bersihkanBuffer();

    if (mode != 1 && mode != 2) {
        printf("[!] Pilihan tidak valid.\n");
        return;
    }

    for (int i = 0; i < jumlah - 1; i++) {
        int terpilih = i;
        for (int j = i + 1; j < jumlah; j++) {
            if (mode == 1 && daftar[j].jam_mulai < daftar[terpilih].jam_mulai) {
                terpilih = j;
            } else if (mode == 2 && daftar[j].prioritas < daftar[terpilih].prioritas) {
                terpilih = j;
            }
        }
        if (terpilih != i) {
            tukarAktivitas(&daftar[i], &daftar[terpilih]);
        }
    }

    printf("[OK] Data berhasil diurutkan.\n");
    tampilkanSemuaAktivitas(daftar, jumlah);
}

void cariLinear(const Aktivitas daftar[], int jumlah) {
    printf("\nCari berdasarkan:\n");
    printf("1. Kategori\n");
    printf("2. Sesi waktu\n");
    printf("Pilihan: ");

    int mode;
    if (scanf("%d", &mode) != 1) {
        mode = 0;
    }
    bersihkanBuffer();

    char target[20];
    if (mode == 1) {
        printf("Masukkan kategori (Kuliah/Praktikum/Tugas/Organisasi/Pribadi): ");
    } else if (mode == 2) {
        printf("Masukkan sesi (Pagi/Siang/Sore/Malam): ");
    } else {
        printf("[!] Pilihan tidak valid.\n");
        return;
    }

    fgets(target, sizeof(target), stdin);
    hapusNewLine(target);

    int ketemu = 0;
    for (int i = 0; i < jumlah; i++) {
        const char *nilai = (mode == 1) ? daftar[i].kategori : daftar[i].sesi_waktu;
        if (samaCaseInsensitive(nilai, target)) {
            printf("- [ID %d] %s | %s | %d menit | P%d\n",
                   daftar[i].id, daftar[i].judul, daftar[i].hari,
                   daftar[i].durasi_menit, daftar[i].prioritas);
            ketemu = 1;
        }
    }
    if (!ketemu) {
        printf("[!] Data tidak ditemukan.\n");
    }
}

void cariBinary(Aktivitas daftar[], int jumlah) {
    for (int i = 0; i < jumlah - 1; i++) {
        int terpilih = i;
        for (int j = i + 1; j < jumlah; j++) {
            if (daftar[j].id < daftar[terpilih].id) {
                terpilih = j;
            }
        }
        if (terpilih != i) {
            tukarAktivitas(&daftar[i], &daftar[terpilih]);
        }
    }

    printf("Masukkan ID yang dicari: ");
    int target;
    if (scanf("%d", &target) != 1) {
        bersihkanBuffer();
        printf("[!] ID harus berupa angka.\n");
        return;
    }
    bersihkanBuffer();

    int kiri = 0;
    int kanan = jumlah - 1;
    while (kiri <= kanan) {
        int tengah = kiri + (kanan - kiri) / 2;
        if (daftar[tengah].id == target) {
            printf("[OK] Aktivitas ditemukan (data diurutkan menurut ID untuk binary search):\n");
            printf("- [ID %d] %s | %s | %02d:%02d | %d menit | %s | P%d\n",
                   daftar[tengah].id, daftar[tengah].judul, daftar[tengah].hari,
                   daftar[tengah].jam_mulai / 100, daftar[tengah].jam_mulai % 100,
                   daftar[tengah].durasi_menit, daftar[tengah].kategori,
                   daftar[tengah].prioritas);
            return;
        }
        if (daftar[tengah].id < target) {
            kiri = tengah + 1;
        } else {
            kanan = tengah - 1;
        }
    }

    printf("[!] Data dengan ID %d tidak ditemukan.\n", target);
}

void cariAktivitas(Aktivitas daftar[], int jumlah) {
    if (jumlah == 0) {
        printf("\n[!] Belum ada data untuk dicari.\n");
        return;
    }

    printf("\nMetode pencarian:\n");
    printf("1. Linear Search (kategori/sesi)\n");
    printf("2. Binary Search (ID)\n");
    printf("Pilihan: ");

    int mode;
    if (scanf("%d", &mode) != 1) {
        mode = 0;
    }
    bersihkanBuffer();

    if (mode == 1) cariLinear(daftar, jumlah);
    else if (mode == 2) cariBinary(daftar, jumlah);
    else printf("[!] Pilihan tidak valid.\n");
}

int main(void) {
    Aktivitas daftar[MAX_AKTIVITAS];
    memset(&daftar, 0, sizeof(daftar));
    int jumlah = 0;
    int pilihan;

    inisialisasiDataContoh(daftar, &jumlah);

    do {
        printf("\n========================================\n");
        printf(" SISTEM AKTIVITAS HARIAN MAHASISWA\n");
        printf("========================================\n");
        printf("1. Tambah Aktivitas\n");
        printf("2. Tampilkan Semua Aktivitas\n");
        printf("3. Rekap & Analisis Beban Waktu\n");
        printf("4. Urutkan Aktivitas\n");
        printf("5. Cari Aktivitas\n");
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
            case 3:
                olahRekapAktivitas(daftar, jumlah);
                break;
            case 4:
                urutkanAktivitas(daftar, jumlah);
                break;
            case 5:
                cariAktivitas(daftar, jumlah);
                break;
            case 0:
                printf("\nTerima kasih. Program selesai.\n");
                break;
            default:
                printf("\n[!] Pilihan menu tidak valid.\n");
        }
    } while (pilihan != 0);

    return 0;
}