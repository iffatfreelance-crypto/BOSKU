//
// Created by Ade on 24/12/2026.
//

#ifndef BOSKU_MODELS_H
#define BOSKU_MODELS_H

#include <stdint.h>

typedef enum {
    ROLE_ADMIN = 0,
    ROLE_MONTIR = 1,
    ROLE_KASIR = 2
} RoleKaryawan;

typedef enum {
    TIPE_WALKIN    = 0,
    TIPE_RESERVASI = 1
} TipeLayanan;

typedef enum {
    SRV_MENUNGGU   = 0,
    SRV_DIPROSES   = 1,
    SRV_TUNGGU_BYR = 2,
    SRV_SELESAI    = 3,
    SRV_DIBATALKAN = 4
} StatusServis;

typedef enum {
    PNJ_TUNGGU_BYR = 0,
    PNJ_SELESAI    = 1
} StatusPenjualan;

typedef struct {
    char    id_karyawan[16];
    char    nama[51];
    char    username[51];
    char    password[65];
    int     role;
    int     is_active;
} Karyawan;

typedef struct {
    char    kode_layanan[16];
    char    nama_layanan[51];
    int64_t harga_layanan;
    int estimasi_waktu;
    int kuota_layanan;
    int is_active;
} Layanan;

typedef struct {
    char    kode_part[16];
    char    nama_part[51];
    int stok;
    int64_t harga_satuan;
    int is_active;
} SukuCadang;

typedef struct {
    char    id_servis[16];
    char    kode_layanan[16];
    char    id_karyawan[16];
    char    nama_pelanggan[51];
    char    no_telepon[16];
    char    no_polisi[16];
    char    keluhan[151];
    int     tipe_layanan;
    char    tanggal_servis[11]; // YYYY-MM-DD
    char    jam_servis[6];      // HH:MM
    int     status_servis;
    char    alasan_batal[101];
    char    waktu_bayar[17];    // YYYY-MM-DD HH:MM
    int64_t total_tagihan;
    int64_t nominal_bayar;
} Servis;

typedef struct {
    char    id_servis[16];
    char    kode_part[16];
    int     qty;
    int64_t harga_satuan;
} DetailServisPart;

typedef struct {
    char    id_penjualan[16];
    char    id_karyawan[16];
    char    tanggal_waktu[17];  // YYYY-MM-DD HH:MM
    int status_penjualan;
    char    waktu_bayar[17];    // YYYY-MM-DD HH:MM
    int64_t total_tagihan;
    int64_t nominal_bayar;
} PenjualanPart;

typedef struct {
    char    id_penjualan[16];
    char    kode_part[16];
    int qty;
    int64_t harga_satuan;
} DetailPenjualanPart;

#endif //BOSKU_MODELS_H
