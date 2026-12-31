//
// Created by Ade on 24/12/2026.
//
#include <stdio.h>
#include <string.h>
#include "karyawan.h"

#define FILE_KARYAWAN "data/karyawan.dat"

void menu_karyawan(void) {
    int pilihan;

    do {
        printf("\n==== Kelola Karyawan ====\n");
        printf("1. Tambah Karyawan\n");
        printf("2. Tampilkan Karyawan\n");
        printf("3. Hapus Karyawan\n");
        printf("0. Kembali\n");
        printf("Masukkan pilihan: ");

        if (scanf("%d", &pilihan) != 1) {
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF) {
            }
            printf("Input harus berupa angka!\n");
            pilihan = -1;
            continue;
        }
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF) {
        }

        switch (pilihan) {
            case 1:
                tambah_karyawan();
                break;
            case 2:
                tampil_karyawan();
                break;
            case 3:
                hapus_karyawan();
                break;
            case 0:
                break;
            default:
                printf("Pilihan tidak tersedia!\n");
                break;
        }
    } while (pilihan != 0); 
    }


int hitung_karyawan(void) {
    FILE* fp = fopen(FILE_KARYAWAN, "rb");
    Karyawan temp;
    int i = 0;

    if (fp == NULL) {
        return 0;
    }

    while (fread(&temp, sizeof(Karyawan), 1, fp) == 1) {
        i++;
    }

    fclose(fp);
    return i;
}

void init_admin_default (void) {
    if (hitung_karyawan() > 0) {
        return;
    }

    Karyawan admin = {0};

    strcpy(admin.id_karyawan, "KRY-001");
    strcpy(admin.nama, "Administrator");
    strcpy(admin.username, "admin");
    strcpy(admin.password, "password");
    admin.role =  ROLE_ADMIN;
    admin.is_active = 1;

    FILE *fp = fopen(FILE_KARYAWAN, "ab");
    if (fp == NULL) {
        return;
    }
    fwrite(&admin, sizeof(admin), 1, fp);
    fclose(fp);
}

int cek_username_ada(const char *username) {
    FILE *fp = fopen(FILE_KARYAWAN, "rb");
    Karyawan temp;

    if (fp == NULL) {
        return 0;
    }

    // menambahkan update untuk cek username, hanya username aktif saja
    while (fread(&temp, sizeof(Karyawan), 1, fp) == 1) {
        if (strcmp(temp.username, username) == 0 && temp.is_active == 1) {
            fclose(fp);
            return 1;
        }
    }
    fclose(fp);
    return 0;
}

int cari_karyawan_login(const char *username, const char *password, Karyawan *hasil) {
    FILE *fp = fopen(FILE_KARYAWAN, "rb");
    Karyawan temp;
    if (fp == NULL) {
        return 0;
    }

    while (fread(&temp, sizeof(Karyawan), 1, fp) == 1) {
        if (temp.is_active == 1 && strcmp(temp.username, username) == 0 && strcmp(temp.password, password) == 0) {
            *hasil = temp;
            fclose(fp);
            return 1;
        }
    }

    fclose(fp);
    return 0;
}

void tambah_karyawan(void) {
    Karyawan newKaryawan = {0};
    sprintf(newKaryawan.id_karyawan, "KRY-%03d", hitung_karyawan() + 1);

    printf("Masukkan nama karyawan : ");
    scanf(" %50[^\n]", newKaryawan.nama);

    printf("Masukkan username karyawan : ");
    scanf(" %50s", newKaryawan.username);

    while (cek_username_ada(newKaryawan.username) != 0) {
        printf("Username sudah digunakan!\n");
        printf("Masukkan username karyawan : ");
        scanf(" %50s", newKaryawan.username);
    }

    printf("Masukkan password karyawan : ");
    scanf(" %64s", newKaryawan.password);

    int tempRole;

    printf("Masukkan role karyawan : ");
    scanf("%d", &tempRole);

    while (tempRole > 2 || tempRole < 0) {
        printf("Masukkan role karyawan : ");
        scanf("%d", &tempRole);
    }

    newKaryawan.role = tempRole;
    newKaryawan.is_active = 1;

    FILE *fp = fopen(FILE_KARYAWAN, "ab");
    if (fp == NULL) {
        return;
    }

    fwrite(&newKaryawan, sizeof(newKaryawan), 1, fp);
    fclose(fp);
}

static const char *get_nama_role(int role) {
    switch (role) {
        case ROLE_ADMIN:
            return "Admin";
        case ROLE_MONTIR:
            return "Montir";
        case ROLE_KASIR:
            return "Kasir";
        default:
            return "Unknown";

    }
}

void tampil_karyawan(void) {
    FILE *fp = fopen(FILE_KARYAWAN, "rb");
    if (fp == NULL) {
        printf("Belum ada data karyawan.\n");
        return;
    }

    printf("%-10s | %-25s | %-18s | %-10s\n", "ID", "NAMA", "USERNAME", "ROLE");
    printf("------------------------------\n");

    int ada = 0;
    Karyawan temp;

    while (fread(&temp, sizeof(Karyawan), 1, fp) == 1) {
        if (temp.is_active == 1) {
            printf("%-10s | %-25s | %-18s | %-10s\n", temp.id_karyawan, temp.nama, temp.username, get_nama_role(temp.role));
            ada = 1;
        }
    }

    if (ada == 0) {
        printf("Belum ada karyawan aktif\n");
    }
    fclose(fp);
}

void hapus_karyawan(void) {
    tampil_karyawan();

    char target_id[16];

    printf("masukkan id target yang ingin dihapus : ");
    scanf(" %15s", target_id);

    if (strcmp(target_id, "KRY-001") == 0) {
        printf("Akun admin utama tidak boleh dihapus\n");
        return;
    }

    FILE *fp = fopen(FILE_KARYAWAN, "r+b");
    if (fp == NULL) {
        printf("Error saat membuka file!\n"); // bisa direfactor untuk reusable (error handling)
        return;
    }

    int found = 0;
    Karyawan temp;

    while (fread(&temp, sizeof(Karyawan), 1, fp) == 1) {
        if (temp.is_active == 1 && strcmp(temp.id_karyawan, target_id) == 0) {
            temp.is_active = 0;
            fseek(fp, -(long)sizeof(Karyawan), SEEK_CUR);
            fwrite(&temp, sizeof(Karyawan), 1, fp);
            found = 1;
            break;
        }
    }

    if (found == 0) {
        printf("Karyawan dengan id %s tidak ditemukan\n", target_id);
    } else {
        printf("Karyawan berhasil dinonaktifkan\n");
    }

    fclose(fp);
    tampil_karyawan();

}


