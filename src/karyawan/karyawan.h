//
// Created by Ade on 24/12/2026.
//

#ifndef BOSKU_KARYAWAN_H
#define BOSKU_KARYAWAN_H
#include "core/models.h"


int hitung_karyawan(void);

void init_admin_default(void);

int cek_username_ada(const char *username);

int cari_karyawan_login(const char *username, const char *password, Karyawan *hasil);

void tambah_karyawan(void);
void tampil_karyawan(void);
void hapus_karyawan(void);
void menu_karyawan(void);
#endif //BOSKU_KARYAWAN_H
