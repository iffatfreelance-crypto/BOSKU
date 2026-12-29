
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#include "layanan.h"

#define FILE_LAYANAN "data/layanan.dat"
static int baca_teks(const char *label, char *buffer, size_t ukuran) {
    printf("%s", label);

    if (fgets(buffer, (int)ukuran, stdin) == NULL) {
        return 0;
    }

    buffer[strcspn(buffer, "\n")] = '\0';

    size_t awal = 0;
    while (isspace((unsigned char)buffer[awal])) {
        awal++;
    }

    memmove(buffer, buffer + awal, strlen(buffer + awal) + 1);

    size_t panjang = strlen(buffer);
    while (panjang > 0 && isspace((unsigned char)buffer[panjang - 1])) {
        buffer[--panjang] = '\0';
    }

    return buffer[0] != '\0';
}

static int cek_kode_layanan_ada(const char *kode) {
    FILE *file = fopen(FILE_LAYANAN, "rb");

    if (file == NULL) {
        return 0;
    }

    Layanan layanan;

    while (fread(&layanan, sizeof(Layanan), 1, file) == 1) {
        if (strcmp(layanan.kode_layanan, kode) == 0) {
            fclose(file);
            return 1;
        }
    }

    fclose(file);
    return 0;
}

static int baca_angka(const char *label, int *hasil) {
    char buffer[100];
    char *akhir;
    long angka;

    if (!baca_teks(label, buffer, sizeof(buffer))) {
        printf("Input tidak boleh kosong!\n");
        return 0;
    }

    angka = strtol(buffer, &akhir, 10);

    if (*akhir != '\0' || angka <= 0 || angka > 1000000000) {
        printf("Input harus berupa angka positif yang valid!\n");
        return 0;
    }

    *hasil = (int)angka;
    return 1;
}

void tambah_layanan(void) {
    Layanan layanan = {0};
    int harga, estimasi, kuota;

    printf("\n=== TAMBAH LAYANAN ===\n");

    while (1) {
        if (!baca_teks("Kode layanan: ", layanan.kode_layanan,
                       sizeof(layanan.kode_layanan))) {
            printf("Kode tidak boleh kosong!\n");
            continue;
                       }

        if (cek_kode_layanan_ada(layanan.kode_layanan)) {
            printf("Kode layanan sudah digunakan!\n");
            continue;
        }

        break;
    }

    while (!baca_teks("Nama layanan: ", layanan.nama_layanan,
                      sizeof(layanan.nama_layanan))) {
        printf("Nama layanan tidak boleh kosong!\n");
                      }

    while (!baca_angka("Harga layanan: ", &harga)) {
        printf("Masukkan harga yang valid!\n");
    }

    while (!baca_angka("Estimasi waktu (menit): ", &estimasi)) {
        printf("Masukkan estimasi yang valid!\n");
    }

    while (!baca_angka("Kuota layanan: ", &kuota)) {
        printf("Masukkan kuota yang valid!\n");
    }

    layanan.harga_layanan = harga;
    layanan.estimasi_waktu = estimasi;
    layanan.kuota_layanan = kuota;
    layanan.is_active = 1;

    FILE *file = fopen(FILE_LAYANAN, "ab");

    if (file == NULL) {
        printf("Gagal membuka file data layanan!\n");
        return;
    }

    if (fwrite(&layanan, sizeof(Layanan), 1, file) == 1) {
        printf("Layanan berhasil ditambahkan!\n");
    } else {
        printf("Gagal menyimpan data layanan!\n");
    }

    fclose(file);
}

void tampil_layanan(void) {
    FILE *file = fopen(FILE_LAYANAN, "rb");

    if (file == NULL) {
        printf("\nBelum ada data layanan.\n");
        return;
    }

    Layanan layanan;
    int jumlah = 0;

    printf("\n================ DATA LAYANAN ================\n");
    printf("%-12s %-25s %-12s %-12s %-10s\n",
           "KODE", "NAMA", "HARGA", "ESTIMASI", "KUOTA");

    while (fread(&layanan, sizeof(Layanan), 1, file) == 1) {
        if (layanan.is_active == 1) {
            printf("%-12s %-25s %-12lld %-12d %-10d\n",
                   layanan.kode_layanan,
                   layanan.nama_layanan,
                   (long long)layanan.harga_layanan,
                   layanan.estimasi_waktu,
                   layanan.kuota_layanan);

            jumlah++;
        }
    }

    if (jumlah == 0) {
        printf("Belum ada layanan aktif.\n");
    }

    printf("===============================================\n");
    fclose(file);
}

void cari_tampil_layanan(void) {
    char kata_kunci[51];
    Layanan layanan;
    int ditemukan = 0;

    if (!baca_teks("Masukkan kode atau nama layanan: ",
                   kata_kunci, sizeof(kata_kunci))) {
        printf("Kata kunci tidak boleh kosong!\n");
        return;
                   }

    FILE *file = fopen(FILE_LAYANAN, "rb");

    if (file == NULL) {
        printf("Data layanan belum tersedia.\n");
        return;
    }

    printf("\n=== HASIL PENCARIAN LAYANAN ===\n");

    while (fread(&layanan, sizeof(Layanan), 1, file) == 1) {
        if (layanan.is_active == 1 &&
            (strstr(layanan.kode_layanan, kata_kunci) != NULL ||
             strstr(layanan.nama_layanan, kata_kunci) != NULL)) {

            printf("\nKode       : %s\n", layanan.kode_layanan);
            printf("Nama       : %s\n", layanan.nama_layanan);
            printf("Harga      : %lld\n", (long long)layanan.harga_layanan);
            printf("Estimasi   : %d menit\n", layanan.estimasi_waktu);
            printf("Kuota      : %d\n", layanan.kuota_layanan);

            ditemukan = 1;
             }
    }

    if (!ditemukan) {
        printf("Layanan tidak ditemukan.\n");
    }

    fclose(file);
}

void update_layanan(void) {
    char kode[16];
    Layanan layanan;
    int ditemukan = 0;
    int harga, estimasi, kuota;

    printf("\n=== UPDATE LAYANAN ===\n");

    if (!baca_teks("Masukkan kode layanan: ", kode, sizeof(kode))) {
        printf("Kode tidak boleh kosong!\n");
        return;
    }

    FILE *file = fopen(FILE_LAYANAN, "r+b");

    if (file == NULL) {
        printf("Data layanan belum tersedia.\n");
        return;
    }

    while (fread(&layanan, sizeof(Layanan), 1, file) == 1) {
        if (strcmp(layanan.kode_layanan, kode) == 0 &&
            layanan.is_active == 1) {
            ditemukan = 1;
            break;
            }
    }

    if (!ditemukan) {
        printf("Layanan tidak ditemukan.\n");
        fclose(file);
        return;
    }

    printf("Nama lama: %s\n", layanan.nama_layanan);

    while (!baca_teks("Nama baru: ", layanan.nama_layanan,
                      sizeof(layanan.nama_layanan))) {
        printf("Nama tidak boleh kosong!\n");
                      }

    while (!baca_angka("Harga baru: ", &harga)) {
        printf("Masukkan harga yang valid!\n");
    }

    while (!baca_angka("Estimasi baru (menit): ", &estimasi)) {
        printf("Masukkan estimasi yang valid!\n");
    }

    while (!baca_angka("Kuota baru: ", &kuota)) {
        printf("Masukkan kuota yang valid!\n");
    }

    layanan.harga_layanan = harga;
    layanan.estimasi_waktu = estimasi;
    layanan.kuota_layanan = kuota;

    fseek(file, -(long)sizeof(Layanan), SEEK_CUR);

    if (fwrite(&layanan, sizeof(Layanan), 1, file) == 1) {
        printf("Data layanan berhasil diperbarui!\n");
    } else {
        printf("Gagal memperbarui data layanan!\n");
    }

    fclose(file);
}

void hapus_layanan(void) {
    char kode[16];
    Layanan layanan;
    int ditemukan = 0;

    printf("\n=== HAPUS LAYANAN ===\n");

    if (!baca_teks("Masukkan kode layanan: ", kode, sizeof(kode))) {
        printf("Kode tidak boleh kosong!\n");
        return;
    }

    FILE *file = fopen(FILE_LAYANAN, "r+b");

    if (file == NULL) {
        printf("Data layanan belum tersedia.\n");
        return;
    }

    while (fread(&layanan, sizeof(Layanan), 1, file) == 1) {
        if (strcmp(layanan.kode_layanan, kode) == 0 &&
            layanan.is_active == 1) {
            ditemukan = 1;
            break;
            }
    }

    if (!ditemukan) {
        printf("Layanan tidak ditemukan atau sudah tidak aktif.\n");
        fclose(file);
        return;
    }

    layanan.is_active = 0;

    fseek(file, -(long)sizeof(Layanan), SEEK_CUR);

    if (fwrite(&layanan, sizeof(Layanan), 1, file) == 1) {
        printf("Layanan berhasil dinonaktifkan!\n");
    } else {
        printf("Gagal menonaktifkan layanan!\n");
    }

    fclose(file);
}

void menu_layanan(void) {
    int pilihan;
    char input[100];
    char *akhir;
    long angka;

    do {
        printf("\n========== MASTER LAYANAN ==========\n");
        printf("1. Tambah Layanan\n");
        printf("2. Tampilkan Layanan\n");
        printf("3. Cari Layanan\n");
        printf("4. Update Layanan\n");
        printf("5. Hapus Layanan\n");
        printf("0. Kembali\n");
        printf("====================================\n");

        if (!baca_teks("Pilih menu: ", input, sizeof(input))) {
            printf("Pilihan tidak boleh kosong!\n");
            continue;
        }

        angka = strtol(input, &akhir, 10);

        if (*akhir != '\0' || angka < 0 || angka > 5) {
            printf("Pilihan tidak valid!\n");
            continue;
        }

        pilihan = (int)angka;

        switch (pilihan) {
            case 1: tambah_layanan(); break;
            case 2: tampil_layanan(); break;
            case 3: cari_tampil_layanan(); break;
            case 4: update_layanan(); break;
            case 5: hapus_layanan(); break;
            case 0: printf("Kembali ke menu sebelumnya.\n"); break;
        }

    } while (pilihan != 0);
}
