//
// Created by Ade on 24/12/2026.
//
#include <stdio.h>
#include <string.h>
#include "karyawan.h"

#define FILE_KARYAWAN "data/karyawan.dat"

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

    while (fread(&temp, sizeof(Karyawan), 1, fp) == 1) {
        if (strcmp(temp.username, username) == 0) {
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

void tambah_karyawan() {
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

void tampil_karyawan(void) {

}

void hapus_karyawan(void) {

}

