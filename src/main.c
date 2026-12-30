//
// Created by Ade on 24/12/2026.
//
#include <direct.h>
#include <stdio.h>

#include "karyawan/karyawan.h"
#include "login/login.h"
#include "suku_cadang/suku_cadang.h"
#include "core/ui.h"

static void bersihkan_buffer(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
    }
}

static int baca_pilihan_menu(int *pilihan) {
    if (scanf("%d", pilihan) != 1) {
        bersihkan_buffer();
        return 0;
    }
    bersihkan_buffer();
    return 1;
}

static void menu_admin(const Karyawan *admin) {
    int pilihan = -1;

    do {
        printf("\n==== Menu Admin (%s) ====\n", admin->nama);
        printf("1. katalog\n");
        printf("2. reservasi\n");
        printf("3. pembayaran dan laporan\n");
        printf("4. Riwayat\n");
        printf("5. sparepart\n");
        printf("6. Layanan\n");
        printf("7. pengguna\n");
        printf("0. logout\n");
        printf("Masukkan pilihan : ");

        if (!baca_pilihan_menu(&pilihan)) {
            printf("Input tidak valid! Masukkan angka 0-7.\n");
            pilihan = -1;
            continue;
        }

        switch (pilihan) {
            case 1:
                printf("Fitur Katalog belum tersedia..\n");
                break;
            case 2:
                printf("Fitur Reservasi belum tersedia.\n");
                break;
            case 3:
                printf("Fitur Pembayaran dan Laporan belum tersedia.\n");
                break;
            case 4:
                printf("Fitur Riwayat belum tersedia.\n");
                break;
            case 5:
                menu_suku_cadang();
                break;
            case 6:
                printf("Fitur Layanan belum tersedia.\n");
                break;
            case 7:
                printf("Fitur Pengguna belum tersedia di menu ini.\n");
                break;
            case 0:
                printf("Logout berhasil.\n");
                break;
            default:
                printf("Pilihan tidak tersedia! Masukkan angka 0-8.\n");
                break;
        }
    } while (pilihan != 0);
}

int main() {
    // _mkdir("data");
    // init_admin_default();
    //
    // int choice = -1;
    // Karyawan sesiKaryawan = {0};
    //
    // do {
    //     printf("\n---- Selamat datang di bengkel BOSKU ----\n");
    //     printf("1. Login\n");
    //     printf("0. Keluar\n");
    //
    //     printf("Masukkan pilihan : ");
    //     if (!baca_pilihan_menu(&choice)) {
    //         printf("Input tidak valid! Masukkan angka 0 atau 1.\n");
    //         choice = -1;
    //         continue;
    //     }
    //
    //     switch (choice) {
    //         case 1: {
    //             int authStatus = login(&sesiKaryawan);
    //             bersihkan_buffer();
    //             if (authStatus) {
    //                 switch (sesiKaryawan.role) {
    //                     case ROLE_ADMIN:
    //                         menu_admin(&sesiKaryawan);
    //                         break;
    //                     case ROLE_MONTIR:
    //                         printf("Menu Montir - %s\n", sesiKaryawan.nama);
    //                         break;
    //                     case ROLE_KASIR:
    //                         printf("Menu Kasir - %s\n", sesiKaryawan.nama);
    //                         break;
    //                     default:
    //                         printf("Role tidak dikenali.\n");
    //                         break;
    //                 }
    //             }
    //             break;
    //         }
    //         case 0:
    //             printf("Terima kasih. Program selesai.\n");
    //             break;
    //         default:
    //             printf("Pilihan tidak valid!\n");
    //             break;
    //     }
    // } while (choice != 0);
    ui_init("BOSKU - Test Primitif");
    ui_clear();
    ui_set_cursor(0);

    ui_gotoxy(4, 2);
    ui_set_color(UI_CLR_TEXT);
    printf("BOSKU PANEL");

    ui_gotoxy(4, 4);
    ui_set_color(UI_CLR_ACCENT);
    printf("  > Kelola Karyawan  ");

    ui_gotoxy(4, 5);
    ui_set_color(UI_CLR_MUTED);
    printf("    Kelola Layanan   ");

    ui_gotoxy(4, 7);
    ui_set_color(UI_CLR_ERROR);
    printf("Contoh pesan error");

    ui_reset_color();
    getchar();

    ui_clear();
    ui_set_cursor(1);

    return 0;
}
