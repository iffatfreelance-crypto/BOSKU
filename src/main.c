//
// Created by Ade on 24/12/2026.
//
#include <direct.h>
#include <stdio.h>

#include "karyawan/karyawan.h"
#include "login/login.h"

static void menu_admin(void) {
    printf("Menu admin\n");
}

int main() {
    _mkdir("data");
    init_admin_default();

    int choice, authStatus;
    Karyawan sesiKaryawan = {0};

    do {
        printf("---- Selamat datang di bengkel BOSKU ----\n");
        printf("1. Login\n");
        printf("0. Keluar\n");

        printf("Masukkan pilihan : ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                if (login(&sesiKaryawan)) {
                    switch (sesiKaryawan.role) {
                        case ROLE_ADMIN:
                            menu_admin();
                            break;
                        case ROLE_MONTIR:
                            printf("Menu Montir - %s\n", sesiKaryawan.nama);
                            break;
                        case ROLE_KASIR:
                            printf("Menu Kasir - %s\n", sesiKaryawan.nama);
                            break;
                    }
                }
        }
    } while (1);
}
