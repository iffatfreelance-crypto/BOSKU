//
// Created by Iffat on 25/12/2026.
//

#include <stdio.h>
#include <string.h>

#include "suku_cadang.h"

#define FILE_SUKU_CADANG "data/suku_cadang.dat"
#define MAX_STOK 2147483647

/* --- Helper Input Sederhana --- */

static void bersihkan_buffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
    }
}

static int input_angka(const char *pesan) {
    int angka;
    printf("%s", pesan);
    while (scanf("%d", &angka) != 1) {
        bersihkan_buffer();
        printf("Input harus berupa angka!\n%s", pesan);
    }
    bersihkan_buffer();
    return angka;
}

static int64_t input_harga(const char *pesan) {
    long long harga;
    printf("%s", pesan);
    while (scanf("%lld", &harga) != 1) {
        bersihkan_buffer();
        printf("Input harus berupa angka!\n%s", pesan);
    }
    bersihkan_buffer();
    return (int64_t)harga;
}

static void ke_kecil(char *str) {
    for (int i = 0; str[i] != '\0'; i++) {
        if (str[i] >= 'A' && str[i] <= 'Z') {
            str[i] = (char)(str[i] + 32);
        }
    }
}

/* --- Fungsi Pencarian & Sinkronisasi Stok --- */

int cek_kode_part_ada(const char *kode_part) {
    FILE *fp = fopen(FILE_SUKU_CADANG, "rb");
    if (fp == NULL) {
        return 0;
    }

    SukuCadang temp;
    while (fread(&temp, sizeof(SukuCadang), 1, fp) == 1) {
        if (strcmp(temp.kode_part, kode_part) == 0) {
            fclose(fp);
            return 1;
        }
    }

    fclose(fp);
    return 0;
}

int cari_suku_cadang(const char *kode_part, SukuCadang *hasil) {
    FILE *fp = fopen(FILE_SUKU_CADANG, "rb");
    if (fp == NULL) {
        return 0;
    }

    SukuCadang temp;
    while (fread(&temp, sizeof(SukuCadang), 1, fp) == 1) {
        if (temp.is_active == 1 && strcmp(temp.kode_part, kode_part) == 0) {
            if (hasil != NULL) {
                *hasil = temp;
            }
            fclose(fp);
            return 1;
        }
    }

    fclose(fp);
    return 0;
}

int kurangi_stok_part(const char *kode_part, int qty) {
    if (qty <= 0) {
        return 0;
    }

    FILE *fp = fopen(FILE_SUKU_CADANG, "r+b");
    if (fp == NULL) {
        return 0;
    }

    SukuCadang temp;
    while (fread(&temp, sizeof(SukuCadang), 1, fp) == 1) {
        if (temp.is_active == 1 && strcmp(temp.kode_part, kode_part) == 0) {
            if (temp.stok < qty) {
                fclose(fp);
                return 0;
            }

            temp.stok -= qty;
            fseek(fp, -(long)sizeof(SukuCadang), SEEK_CUR);
            fwrite(&temp, sizeof(SukuCadang), 1, fp);
            fclose(fp);
            return 1;
        }
    }

    fclose(fp);
    return 0;
}

int tambah_stok_part(const char *kode_part, int qty) {
    if (qty <= 0) {
        return 0;
    }

    FILE *fp = fopen(FILE_SUKU_CADANG, "r+b");
    if (fp == NULL) {
        return 0;
    }

    SukuCadang temp;
    while (fread(&temp, sizeof(SukuCadang), 1, fp) == 1) {
        if (temp.is_active == 1 && strcmp(temp.kode_part, kode_part) == 0) {
            if (qty > MAX_STOK - temp.stok) {
                fclose(fp);
                return 0;
            }

            temp.stok += qty;
            fseek(fp, -(long)sizeof(SukuCadang), SEEK_CUR);
            fwrite(&temp, sizeof(SukuCadang), 1, fp);
            fclose(fp);
            return 1;
        }
    }

    fclose(fp);
    return 0;
}

int set_stok_part(const char *kode_part, int stok_baru) {
    if (stok_baru < 0) {
        return 0;
    }

    FILE *fp = fopen(FILE_SUKU_CADANG, "r+b");
    if (fp == NULL) {
        return 0;
    }

    SukuCadang temp;
    while (fread(&temp, sizeof(SukuCadang), 1, fp) == 1) {
        if (temp.is_active == 1 && strcmp(temp.kode_part, kode_part) == 0) {
            temp.stok = stok_baru;
            fseek(fp, -(long)sizeof(SukuCadang), SEEK_CUR);
            fwrite(&temp, sizeof(SukuCadang), 1, fp);
            fclose(fp);
            return 1;
        }
    }

    fclose(fp);
    return 0;
}

/* --- Fungsi CRUD Suku Cadang (Admin) --- */

void tambah_suku_cadang(void) {
    SukuCadang baru = {0};

    printf("\n--- Tambah Suku Cadang Baru ---\n");

    printf("Masukkan kode part   : ");
    scanf(" %15s", baru.kode_part);
    bersihkan_buffer();

    while (cek_kode_part_ada(baru.kode_part) != 0) {
        printf("Kode part '%s' sudah terdaftar!\n", baru.kode_part);
        printf("Masukkan kode part   : ");
        scanf(" %15s", baru.kode_part);
        bersihkan_buffer();
    }

    printf("Masukkan nama part   : ");
    scanf(" %50[^\n]", baru.nama_part);
    bersihkan_buffer();

    baru.stok = input_angka("Masukkan stok awal   : ");
    while (baru.stok < 0) {
        printf("Stok tidak boleh negatif!\n");
        baru.stok = input_angka("Masukkan stok awal   : ");
    }

    baru.harga_satuan = input_harga("Masukkan harga satuan: ");
    while (baru.harga_satuan <= 0) {
        printf("Harga satuan harus lebih dari 0!\n");
        baru.harga_satuan = input_harga("Masukkan harga satuan: ");
    }

    baru.is_active = 1;

    FILE *fp = fopen(FILE_SUKU_CADANG, "ab");
    if (fp == NULL) {
        printf("Error saat membuka file!\n");
        return;
    }

    fwrite(&baru, sizeof(SukuCadang), 1, fp);
    fclose(fp);

    printf("Suku cadang '%s - %s' berhasil ditambahkan.\n", baru.kode_part, baru.nama_part);
}

void tampil_suku_cadang(void) {
    FILE *fp = fopen(FILE_SUKU_CADANG, "rb");
    if (fp == NULL) {
        printf("\nBelum ada data suku cadang.\n");
        return;
    }

    printf("\n--- Daftar Suku Cadang Aktif ---\n");
    printf("%-15s | %-30s | %-8s | %-15s\n", "KODE PART", "NAMA PART", "STOK", "HARGA SATUAN");
    printf("-----------------------------------------------------------------------------\n");

    int ada = 0;
    SukuCadang temp;
    while (fread(&temp, sizeof(SukuCadang), 1, fp) == 1) {
        if (temp.is_active == 1) {
            printf("%-15s | %-30s | %-8d | Rp %-12lld\n",
                   temp.kode_part, temp.nama_part, temp.stok, (long long)temp.harga_satuan);
            ada = 1;
        }
    }

    if (ada == 0) {
        printf("Belum ada suku cadang aktif.\n");
    }

    fclose(fp);
}

void cari_tampil_suku_cadang(void) {
    char keyword[51];
    printf("\nMasukkan kode atau nama suku cadang: ");
    scanf(" %50[^\n]", keyword);
    bersihkan_buffer();

    FILE *fp = fopen(FILE_SUKU_CADANG, "rb");
    if (fp == NULL) {
        printf("Belum ada data suku cadang.\n");
        return;
    }

    char key_kecil[51];
    strcpy(key_kecil, keyword);
    ke_kecil(key_kecil);

    printf("\n--- Hasil Pencarian: '%s' ---\n", keyword);
    printf("%-15s | %-30s | %-8s | %-15s\n", "KODE PART", "NAMA PART", "STOK", "HARGA SATUAN");
    printf("-----------------------------------------------------------------------------\n");

    int ketemu = 0;
    SukuCadang temp;
    while (fread(&temp, sizeof(SukuCadang), 1, fp) == 1) {
        if (temp.is_active == 1) {
            char kode_kecil[16];
            char nama_kecil[51];
            strcpy(kode_kecil, temp.kode_part);
            strcpy(nama_kecil, temp.nama_part);
            ke_kecil(kode_kecil);
            ke_kecil(nama_kecil);

            if (strstr(kode_kecil, key_kecil) != NULL || strstr(nama_kecil, key_kecil) != NULL) {
                printf("%-15s | %-30s | %-8d | Rp %-12lld\n",
                       temp.kode_part, temp.nama_part, temp.stok, (long long)temp.harga_satuan);
                ketemu = 1;
            }
        }
    }

    if (ketemu == 0) {
        printf("Suku cadang tidak ditemukan.\n");
    }

    fclose(fp);
}

void update_suku_cadang(void) {
    tampil_suku_cadang();

    char target_kode[16];
    printf("\nMasukkan kode part yang ingin diupdate: ");
    scanf(" %15s", target_kode);
    bersihkan_buffer();

    SukuCadang part;
    if (cari_suku_cadang(target_kode, &part) == 0) {
        printf("Suku cadang '%s' tidak ditemukan atau tidak aktif.\n", target_kode);
        return;
    }

    int pilihan;
    do {
        if (cari_suku_cadang(target_kode, &part) == 0) {
            printf("Data suku cadang sudah tidak tersedia.\n");
            return;
        }

        printf("\n--- Update Suku Cadang [%s] ---\n", part.kode_part);
        printf("Nama saat ini  : %s\n", part.nama_part);
        printf("Stok saat ini  : %d\n", part.stok);
        printf("Harga saat ini : Rp %lld\n", (long long)part.harga_satuan);
        printf("1. Ubah Nama Part\n");
        printf("2. Ubah Harga Satuan\n");
        printf("3. Tambah Stok (Restock)\n");
        printf("4. Kurangi Stok\n");
        printf("5. Set Jumlah Stok Langsung\n");
        printf("0. Kembali\n");

        pilihan = input_angka("Pilih bagian yang ingin diupdate: ");

        switch (pilihan) {
            case 1: {
                char nama_baru[51];
                printf("Masukkan nama part baru: ");
                scanf(" %50[^\n]", nama_baru);
                bersihkan_buffer();

                FILE *fp = fopen(FILE_SUKU_CADANG, "r+b");
                if (fp == NULL) {
                    printf("Error saat membuka file!\n");
                    break;
                }

                SukuCadang temp;
                while (fread(&temp, sizeof(SukuCadang), 1, fp) == 1) {
                    if (temp.is_active == 1 && strcmp(temp.kode_part, target_kode) == 0) {
                        strcpy(temp.nama_part, nama_baru);
                        fseek(fp, -(long)sizeof(SukuCadang), SEEK_CUR);
                        fwrite(&temp, sizeof(SukuCadang), 1, fp);
                        break;
                    }
                }
                fclose(fp);
                printf("Nama part berhasil diperbarui.\n");
                break;
            }
            case 2: {
                int64_t harga_baru = input_harga("Masukkan harga satuan baru: ");
                while (harga_baru <= 0) {
                    printf("Harga satuan harus lebih dari 0!\n");
                    harga_baru = input_harga("Masukkan harga satuan baru: ");
                }

                FILE *fp = fopen(FILE_SUKU_CADANG, "r+b");
                if (fp == NULL) {
                    printf("Error saat membuka file!\n");
                    break;
                }

                SukuCadang temp;
                while (fread(&temp, sizeof(SukuCadang), 1, fp) == 1) {
                    if (temp.is_active == 1 && strcmp(temp.kode_part, target_kode) == 0) {
                        temp.harga_satuan = harga_baru;
                        fseek(fp, -(long)sizeof(SukuCadang), SEEK_CUR);
                        fwrite(&temp, sizeof(SukuCadang), 1, fp);
                        break;
                    }
                }
                fclose(fp);
                printf("Harga satuan berhasil diperbarui.\n");
                break;
            }
            case 3: {
                int jumlah = input_angka("Masukkan jumlah stok tambahan: ");
                while (jumlah <= 0) {
                    printf("Jumlah tambahan harus lebih dari 0!\n");
                    jumlah = input_angka("Masukkan jumlah stok tambahan: ");
                }

                if (tambah_stok_part(target_kode, jumlah)) {
                    printf("Stok berhasil ditambah (+%d).\n", jumlah);
                } else {
                    printf("Gagal menambah stok (melebihi batas maksimal).\n");
                }
                break;
            }
            case 4: {
                if (part.stok == 0) {
                    printf("Stok sudah 0, tidak dapat dikurangi!\n");
                    break;
                }

                int jumlah = input_angka("Masukkan jumlah pengurangan stok: ");
                while (jumlah <= 0) {
                    printf("Jumlah pengurangan harus lebih dari 0!\n");
                    jumlah = input_angka("Masukkan jumlah pengurangan stok: ");
                }

                if (kurangi_stok_part(target_kode, jumlah)) {
                    printf("Stok berhasil dikurangi (-%d).\n", jumlah);
                } else {
                    printf("Gagal: pengurangan melebihi stok tersedia (%d), stok tidak boleh negatif!\n", part.stok);
                }
                break;
            }
            case 5: {
                int stok_baru = input_angka("Masukkan jumlah stok baru (>= 0): ");
                while (stok_baru < 0) {
                    printf("Stok tidak boleh negatif!\n");
                    stok_baru = input_angka("Masukkan jumlah stok baru (>= 0): ");
                }

                if (set_stok_part(target_kode, stok_baru)) {
                    printf("Stok berhasil diset menjadi %d.\n", stok_baru);
                } else {
                    printf("Gagal mengubah stok.\n");
                }
                break;
            }
            case 0:
                break;
            default:
                printf("Pilihan tidak tersedia!\n");
                break;
        }
    } while (pilihan != 0);
}

void hapus_suku_cadang(void) {
    tampil_suku_cadang();

    char target_kode[16];
    printf("\nMasukkan kode part yang ingin dinonaktifkan: ");
    scanf(" %15s", target_kode);
    bersihkan_buffer();

    SukuCadang part;
    if (cari_suku_cadang(target_kode, &part) == 0) {
        printf("Suku cadang '%s' tidak ditemukan atau sudah nonaktif.\n", target_kode);
        return;
    }

    char konfirmasi;
    printf("Yakin ingin menonaktifkan '%s - %s'? (y/n): ", part.kode_part, part.nama_part);
    scanf(" %c", &konfirmasi);
    bersihkan_buffer();

    if (konfirmasi != 'y' && konfirmasi != 'Y') {
        printf("Penghapusan dibatalkan.\n");
        return;
    }

    FILE *fp = fopen(FILE_SUKU_CADANG, "r+b");
    if (fp == NULL) {
        printf("Error saat membuka file!\n");
        return;
    }

    int found = 0;
    SukuCadang temp;
    while (fread(&temp, sizeof(SukuCadang), 1, fp) == 1) {
        if (temp.is_active == 1 && strcmp(temp.kode_part, target_kode) == 0) {
            temp.is_active = 0;
            fseek(fp, -(long)sizeof(SukuCadang), SEEK_CUR);
            fwrite(&temp, sizeof(SukuCadang), 1, fp);
            found = 1;
            break;
        }
    }

    fclose(fp);

    if (found == 1) {
        printf("Suku cadang '%s' berhasil dinonaktifkan.\n", target_kode);
    } else {
        printf("Gagal menonaktifkan suku cadang '%s'.\n", target_kode);
    }
}

void menu_suku_cadang(void) {
    int pilihan;
    do {
        printf("\n==== Kelola Suku Cadang ====\n");
        printf("1. Tambah Suku Cadang\n");
        printf("2. Tampilkan Semua Suku Cadang\n");
        printf("3. Cari Suku Cadang\n");
        printf("4. Update Data & Stok Suku Cadang\n");
        printf("5. hapus Suku Cadang\n");
        printf("0. Kembali ke Menu Admin\n");

        pilihan = input_angka("Masukkan pilihan: ");

        switch (pilihan) {
            case 1:
                tambah_suku_cadang();
                break;
            case 2:
                tampil_suku_cadang();
                break;
            case 3:
                cari_tampil_suku_cadang();
                break;
            case 4:
                update_suku_cadang();
                break;
            case 5:
                hapus_suku_cadang();
                break;
            case 0:
                break;
            default:
                printf("Pilihan tidak tersedia!\n");
                break;
        }
    } while (pilihan != 0);
}
