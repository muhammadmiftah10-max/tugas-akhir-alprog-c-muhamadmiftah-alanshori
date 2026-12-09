#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_DATA 25
#define CONTOH_AWAL 6

typedef struct {
    int id;
    char nama[35];
    int kelembaban;     // 0 - 100 (%)
    int batas_min;      // 0 - 100 (%)
    int hari_siram;     // >= 0 (hari terakhir disiram)
    int interval_hari;  // >= 1 (interval siram )
    int skor_prioritas;   // hasil pengolahan prioritas
    char status[15];    // MAU MATI / KUDU DI SIRAM / BIARIN AMAN
} Tanaman;

int baca_angka(const char *prompt, int *hasil) {
    char buf[64], extra;
    printf("%s", prompt);
    if (!fgets(buf, sizeof(buf), stdin)) return 0;
    if (sscanf(buf, "%d %c", hasil, &extra) != 1) return 0;
    return 1;
}

void baca_teks(const char *prompt, char *out, int ukuran) {
    while (1) {
        printf("%s", prompt);
        if (fgets(out, ukuran, stdin)) {
            out[strcspn(out, "\r\n")] = '\0';
            int i = 0;
            while (out[i] && isspace((unsigned char)out[i])) i++;
            if (i > 0) memmove(out, out + i, strlen(out + i) + 1);
            if (strlen(out) > 0) return;
        }
        printf("TEKSAKAN GA BOLEH KOSONG!!!\n");
    }
}

void ke_huruf_kecil(const char *src, char *dst, int ukuran) {
    int i = 0;
    while (src[i] && i < ukuran - 1) {
        dst[i] = (char)tolower((unsigned char)src[i]);
        i++;
    }
    dst[i] = '\0';
}

/*  MENGHITUNG SKOR PRIORITAS & STATUS KONDISI TANAMAN */
void hitung_status_prioritas(Tanaman *t) {
    int kurang_lembab = t->batas_min - t->kelembaban;
    int lewat_hari = t->hari_siram - t->interval_hari;
    int skor = 0;

    if (kurang_lembab > 0) skor += kurang_lembab * 2;
    else skor += (100 - t->kelembaban) / 10;

    if (lewat_hari > 0) skor += lewat_hari * 15;
    else if (lewat_hari == 0) skor += 10;

    t->skor_prioritas = (skor < 0) ? 0 : skor;

    if (kurang_lembab > 15 || lewat_hari > 1) {
        strcpy(t->status, "MAU MATI");
    } else if (kurang_lembab > 0 || lewat_hari >= 0) {
        strcpy(t->status, "KUDU DI SIRAM");
    } else {
        strcpy(t->status, "BIARIN AMAN");
    }
}
/*  DATA CONTOH TANAMAN */
void muat_contoh(Tanaman arr[], int *n) {
    Tanaman awal[CONTOH_AWAL] = {
        {1, "DURIAN HITAM", 60, 40, 2, 4, 0, ""},
        {2, "DURIAN BOTAK", 20, 50, 4, 2, 0, ""},
        {3, "DURIAN PUTIH", 50, 40, 1, 5, 0, ""},
        {4, "DURIAN MERAH", 30, 40, 6, 7, 0, ""},
        {5, "DURIAN PINK", 30, 50, 3, 2, 0, ""},
        {6, "DURIAN UNGU", 70, 20, 1, 3, 0, ""}
    };
    *n = 0;
    for (int i = 0; i < CONTOH_AWAL && *n < MAX_DATA; i++) {
        arr[*n] = awal[i];
        hitung_status_prioritas(&arr[*n]);
        (*n)++;
    }
}

/* TAMBAH DATA TANAMAN */
void tambah_data(Tanaman arr[], int *n) {
    if (*n >= MAX_DATA) {
        printf("\nOVER LOAD (MAXIMAL %d DATA).\n", MAX_DATA);
        return;
    }
    Tanaman baru;
    while (1) {
        if (!baca_angka("ID TANAMAN: ", &baru.id) || baru.id <= 0) {
            printf("ID HARUS BERUPA ANGKA POSITIF!!!\n");
            continue;
        }

        /*KENDALA YANG SUDAH SI ATASI*/
        int kembar = 0;
        for (int i = 0; i < *n; i++) if (arr[i].id == baru.id) kembar = 1;
        if (kembar) printf("ID UDAH DI GUNAKAN!!!\n");
        else break;
    }
    baca_teks("NAMA TANAMAN: ", baru.nama, sizeof(baru.nama));
    while (!baca_angka("KELEMBAPAN TANAH: ", &baru.kelembaban) || baru.kelembaban < 0 || baru.kelembaban > 100)
        printf("HARUS DARI 0 SAMPAI 100 YAAA!!!\n");
    while (!baca_angka("MIN LEMBAB: ", &baru.batas_min) || baru.batas_min < 0 || baru.batas_min > 100)
        printf("HARUS DARI 0 SAMPAI 100 YAAA!!!\n");
    while (!baca_angka("HARI TERAKHIR DI SIRAM: ", &baru.hari_siram) || baru.hari_siram < 0)
        printf("GA BOLEH KURANG DARI 0 YAA!!!\n");
    while (!baca_angka("INTERVAL PENYIRAMAN: ", &baru.interval_hari) || baru.interval_hari < 1)
        printf("MIN 1 HARI\n");

    hitung_status_prioritas(&baru);
    arr[*n] = baru;
    (*n)++;
    printf("[BERHASIL] '%s' DITAMBAHKAN (PRIORITAS: %d%% | STATUS: %s).\n", baru.nama, baru.skor_prioritas, baru.status);
}

/* MENAMPILKAN TABEL DATA & ABSENSI */
void tampilkan_data(const Tanaman arr[], int n) {
    if (n == 0) {
        printf("\nGA ADA DATA TANAMAN!!!\n");
        return;
    }
    int MAU_MATI = 0, siram = 0, BIARIN_AMAN = 0, total_lembab = 0;
    printf("\n%-4s | %-16s | %-8s | %-9s | %-8s | %-7s | %-11s\n",
           "ID", "NAMA", "KELEMBAPAN", "MIN KELEMBAPAN", "HARI/INTERVAL", "PRIORITAS", "STATUS");
    printf("--------------------------------------------------------------------------------\n");
    for (int i = 0; i < n; i++) {
        printf("%-4d | %-16.16s | %6d%% | %7d%% | %3d/%-4d | %7d | %-11s\n",
               arr[i].id, arr[i].nama, arr[i].kelembaban, arr[i].batas_min,
               arr[i].hari_siram, arr[i].interval_hari, arr[i].skor_prioritas, arr[i].status);
        total_lembab += arr[i].kelembaban;
        if (strcmp(arr[i].status, "MAU MATI") == 0) MAU_MATI++;
        else if (strcmp(arr[i].status, "KUDU DI SIRAM") == 0) siram++;
        else BIARIN_AMAN++;
    }
    printf("--------------------------------------------------------------------------------\n");
    printf("ABSEN: TOTAL %d | MAU MATI: %d | KUDU DI SIRAM: %d | BIARIN AMAN: %d | RATA KELEMBAPAN: %.1f%%\n",
           n, MAU_MATI, siram, BIARIN_AMAN, (float)total_lembab / n);
}

/* SORTING DENGAN ASSENDING */
void urutkan_naik(Tanaman arr[], int n) {
    if (n == 0) {
        printf("\nDATA GA ADA, PENCARIAN GAGAL!!!\n");
        return;
    }
    for (int i = 0; i < n - 1; i++) {
        int tukar = 0;
        for (int j = 0; j < n - 1 - i; j++) {
            if (arr[j].skor_prioritas < arr[j + 1].skor_prioritas ||
                (arr[j].skor_prioritas == arr[j + 1].skor_prioritas && arr[j].kelembaban > arr[j + 1].kelembaban)) {
                Tanaman tmp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = tmp;
                tukar = 1;
            }
        }
        if (!tukar) break;
    }
    printf("\n[MANTAPP] DATA BERHASIL DIURUTKAN DENGAN PRIORITAS NIH!!!\n");
    tampilkan_data(arr, n);
}

void urutkan_id_naik(Tanaman arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        int min_idx = i;
        for (int j = i + 1; j < n; j++) if (arr[j].id < arr[min_idx].id) min_idx = j;
        if (min_idx != i) {
            Tanaman tmp = arr[i];
            arr[i] = arr[min_idx];
            arr[min_idx] = tmp;
        }
    }
}

/* SEARCHING BERDASARKAN NAMA */
void cari_nama(const Tanaman arr[], int n) {
    if (n == 0) {
        printf("\nDATA GA ADA, PENCARIAN GAGAL!!!\n");
        return;
    }
    char kunci[35], kunci_kcl[35];
    baca_teks("MASUKAN NAMA TANAMAN: ", kunci, sizeof(kunci));
    ke_huruf_kecil(kunci, kunci_kcl, sizeof(kunci_kcl));

    int ketemu = 0;
    for (int i = 0; i < n; i++) {
        char nama_kcl[35];
        ke_huruf_kecil(arr[i].nama, nama_kcl, sizeof(nama_kcl));
        if (strstr(nama_kcl, kunci_kcl) != NULL) {
            printf("KETEMU -> ID: %d | NAMA: %s | KELEMBAPAN: %d%% | PRIORITAS: %d (%s)\n",
                   arr[i].id, arr[i].nama, arr[i].kelembaban, arr[i].skor_prioritas, arr[i].status);
            ketemu++;
        }
    }
    if (!ketemu) printf("[HASIL] GA ADA TANAMAN NAMANNYA ITU!!! '%s'.\n", kunci);
}

/* SEARCHING BERDASARKAN NOMOR */
void cari_id(Tanaman arr[], int n) {
    if (n == 0) {
        printf("\nDATA GA ADA, PENCARIAN GAGAL!!!\n");
        return;
    }
    int target;
    if (!baca_angka("MASUKAN ID TANAMAN YANG DICARI: ", &target)) {
        printf("ID KUDU BERUPA ANGKA YAA!!!\n");
        return;
    }
    urutkan_id_naik(arr, n);
    int kiri = 0, kanan = n - 1, langkah = 0, idx = -1;
    while (kiri <= kanan) {
        int tengah = kiri + (kanan - kiri) / 2;
        langkah++;
        if (arr[tengah].id == target) { idx = tengah; break; }
        else if (arr[tengah].id < target) kiri = tengah + 1;
        else kanan = tengah - 1;
    }
    if (idx != -1) {
        printf("[Ditemukan - %d langkah] ID: %d | Nama: %s | Lembab: %d%% | Siram: %d/%d hr | %s (Skor %d)\n",
               langkah, arr[idx].id, arr[idx].nama, arr[idx].kelembaban,
               arr[idx].hari_siram, arr[idx].interval_hari, arr[idx].status, arr[idx].skor_prioritas);
    } else {
        printf("[HASIL] ID %d TIDAK DI TEMUKAN (%d PENCARIAN DENGAN URUTAN NOMOR)\n)", target, langkah);
    }
}
/*MENU HOME*/
int main(void) {
    Tanaman data[MAX_DATA];
    int jumlah = 1, menu = -1;
    muat_contoh(data, &jumlah);

    do {
        printf("\n=== MONITORING Tanaman (%d/%d) ===\n", jumlah, MAX_DATA);
        printf("1. TAMBAH DATA TANAMAN\n2. TAMPILKAN DATA & ABSEN\n3. URUTKAN BERDASARKAN PRIORITAS\n");
        printf("4. CARI DENGAN NAMA \n5. CARI DENGAN NOMOR\n0. KELUAR\n");
        if (!baca_angka("PILIH MENU: ", &menu)) {
            printf("MASUKAN ANGKA MENU 0-5 YAA!!!\n");
            menu = -1;
            continue;
        }
        switch (menu) {
            case 1: tambah_data(data, &jumlah); break;
            case 2: tampilkan_data(data, jumlah); break;
            case 3: urutkan_naik(data, jumlah); break;
            case 4: cari_nama(data, jumlah); break;
            case 5: cari_id(data, jumlah); break;
            case 0: printf("SELESAII\n"); break;
            default: printf("MENU GA TERSEDIA\n"); break;
        }
    } while (menu != 0);

    return 0;
}    