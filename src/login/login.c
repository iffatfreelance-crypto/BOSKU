//
// Created by Ade on 25/12/2026.
//
#include <stdio.h>
#include "login.h"
#include "karyawan/karyawan.h"

int login(Karyawan *user_aktif) {
    char username[51], password[65];

    printf("Masukkan username: ");
    scanf(" %50s", username);
    printf("Masukkan password: ");
    scanf(" %64s", password);

    if (cari_karyawan_login(username, password, user_aktif)) {
        printf("Login berhasil!\n");
        printf("Selamat datang %s\n", user_aktif->nama);
        return 1;
    }

    printf("Login gagal!\n");
    return 0;
}
