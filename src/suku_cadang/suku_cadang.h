//
// Created by Iffat on 25/12/2026.
//

#ifndef BOSKU_SUKU_CADANG_H
#define BOSKU_SUKU_CADANG_H

#include "core/models.h"

/* Fungsi pengecekan & sinkronisasi stok (dipakai internal dan modul servis/penjualan) */
int cek_kode_part_ada(const char *kode_part);
int cari_suku_cadang(const char *kode_part, SukuCadang *hasil);
int kurangi_stok_part(const char *kode_part, int qty);
int tambah_stok_part(const char *kode_part, int qty);
int set_stok_part(const char *kode_part, int stok_baru);

/* Fungsi CRUD Suku Cadang (Admin) */
void tambah_suku_cadang(void);
void tampil_suku_cadang(void);
void cari_tampil_suku_cadang(void);
void update_suku_cadang(void);
void hapus_suku_cadang(void);

/* Menu utama pengelolaan suku cadang */
void menu_suku_cadang(void);

#endif //BOSKU_SUKU_CADANG_H
