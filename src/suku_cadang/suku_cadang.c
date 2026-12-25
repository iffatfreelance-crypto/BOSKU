//
// Created by Iffat on 25/12/2026.
//

#include <stdio.h>
#include <string.h>

#include "suku_cadang.h"

#define FILE_SUKU_CADANG "data/suku_cadang.dat"
#define MAX_STOK 10000

/* --- Helper Input & String Sederhana --- */

static int adalah_spasi(char c) {
    return c == ' ' || c == '\t' || c == '\n' || c == '\r';
}

static char ke_huruf_kecil(char c) {
    if (c >= 'A' && c <= 'Z') {
        return (char)(c + ('a' - 'A'));
    }
    return c;
}

static void trim_kanan(char *str) {
    size_t len = strlen(str);
    while (len > 0 && adalah_spasi(str[len - 1])) {
        str[len - 1] = '\0';
        len--;
    }
}

static void salin_tanpa_spasi_tepi(char *dest, const char *src, size_t max_len) {
    while (*src != '\0' && adalah_spasi(*src)) {
        src++;
    }
    strncpy(dest, src, max_len - 1);
    dest[max_len - 1] = '\0';
    trim_kanan(dest);
}

static int baca_baris(const char *prompt, char *buffer, size_t size) {
    char raw[256];
    printf("%s", prompt);
    if (fgets(raw, sizeof(raw), stdin) == NULL) {
        return 0;
    }

    if (strchr(raw, '\n') == NULL) {
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF) {
        }
    }

    salin_tanpa_spasi_tepi(buffer, raw, size);
    return 1;
}

static int baca_kode_part_input(const char *prompt, char *kode_out, size_t size) {
    char temp[64];
    while (1) {
        if (!baca_baris(prompt, temp, sizeof(temp))) {
            return 0;
        }
        if (strlen(temp) == 0) {
            printf("Kode part tidak boleh kosong!\n");
            continue;
        }
        if (strlen(temp) >= size) {
            printf("Kode part maksimal %zu karakter!\n", size - 1);
            continue;
        }

        int ada_spasi = 0;
        for (size_t i = 0; temp[i] != '\0'; i++) {
            if (adalah_spasi(temp[i])) {
                ada_spasi = 1;
                break;
            }
        }
        if (ada_spasi) {
            printf("Kode part tidak boleh mengandung spasi!\n");
            continue;
        }

        strcpy(kode_out, temp);
        return 1;
    }
}

static int baca_int64_valid(const char *prompt, int64_t min_val, int64_t *out_val) {
    char buf[64];
    while (1) {
        if (!baca_baris(prompt, buf, sizeof(buf))) {
            return 0;
        }
        if (buf[0] == '\0') {
            printf("Input tidak boleh kosong!\n");
            continue;
        }

        int i = 0;
        int negatif = 0;
        if (buf[0] == '-') {
            negatif = 1;
            i = 1;
        } else if (buf[0] == '+') {
            i = 1;
        }

        if (buf[i] == '\0') {
            printf("Input harus berupa angka yang valid!\n");
            continue;
        }

        int valid = 1;
        int64_t hasil = 0;
        for (; buf[i] != '\0'; i++) {
            if (buf[i] < '0' || buf[i] > '9') {
                valid = 0;
                break;
            }
            int digit = buf[i] - '0';
            if (hasil > (9000000000000000000LL - digit) / 10) {
                valid = 0;
                break;
            }
            hasil = hasil * 10 + digit;
        }

        if (!valid) {
            printf("Input harus berupa angka yang valid!\n");
            continue;
        }

        if (negatif) {
            hasil = -hasil;
        }

        if (hasil < min_val) {
            printf("Nilai tidak boleh kurang dari %lld!\n", (long long)min_val);
            continue;
        }

        *out_val = hasil;
        return 1;
    }
}

static int baca_int_valid(const char *prompt, int min_val, int max_val, int *out_val) {
    int64_t val = 0;
    while (1) {
        if (!baca_int64_valid(prompt, min_val, &val)) {
            return 0;
        }
        if (val > max_val) {
            if (max_val == MAX_STOK) {
                printf("Nilai melebihi batas maksimal!\n");
            } else {
                printf("Nilai harus berada di antara %d sampai %d!\n", min_val, max_val);
            }
            continue;
        }
        *out_val = (int)val;
        return 1;
    }
}

static int mengandung_kata_kunci(const char *teks, const char *kata_kunci) {
    size_t len_teks = strlen(teks);
    size_t len_key = strlen(kata_kunci);
    if (len_key == 0 || len_key > len_teks) {
        return 0;
    }

    for (size_t i = 0; i <= len_teks - len_key; i++) {
        size_t j = 0;
        while (j < len_key &&
               ke_huruf_kecil(teks[i + j]) == ke_huruf_kecil(kata_kunci[j])) {
            j++;
        }
        if (j == len_key) {
            return 1;
        }
    }
    return 0;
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

static int ubah_stok_delta(const char *kode_part, int delta) {
    FILE *fp = fopen(FILE_SUKU_CADANG, "r+b");
    if (fp == NULL) {
        return 0;
    }

    SukuCadang temp;
    while (fread(&temp, sizeof(SukuCadang), 1, fp) == 1) {
        if (temp.is_active == 1 && strcmp(temp.kode_part, kode_part) == 0) {
            int64_t stok_baru = (int64_t)temp.stok + (int64_t)delta;
            if (stok_baru < 0 || stok_baru > MAX_STOK) {
                fclose(fp);
                return 0;
            }

            temp.stok = (int)stok_baru;
            fseek(fp, -(long)sizeof(SukuCadang), SEEK_CUR);
            size_t written = fwrite(&temp, sizeof(SukuCadang), 1, fp);
            fclose(fp);
            return written == 1;
        }
    }

    fclose(fp);
    return 0;
}

int kurangi_stok_part(const char *kode_part, int qty) {
    if (qty <= 0) {
        return 0;
    }
    return ubah_stok_delta(kode_part, -qty);
}

int tambah_stok_part(const char *kode_part, int qty) {
    if (qty <= 0) {
        return 0;
    }
    return ubah_stok_delta(kode_part, qty);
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
            size_t written = fwrite(&temp, sizeof(SukuCadang), 1, fp);
            fclose(fp);
            return written == 1;
        }
    }

    fclose(fp);
    return 0;
}

/* --- Fungsi CRUD Suku Cadang (Admin) --- */

void tambah_suku_cadang(void) {
    SukuCadang baru = {0};

    printf("\n--- Tambah Suku Cadang Baru ---\n");

    while (1) {
        if (!baca_kode_part_input("Masukkan kode part   : ", baru.kode_part, sizeof(baru.kode_part))) {
            return;
        }
        if (cek_kode_part_ada(baru.kode_part)) {
            printf("Kode part '%s' sudah terdaftar! Gunakan kode lain.\n", baru.kode_part);
            continue;
        }
        break;
    }

    while (1) {
        if (!baca_baris("Masukkan nama part   : ", baru.nama_part, sizeof(baru.nama_part))) {
            return;
        }
        if (strlen(baru.nama_part) == 0) {
            printf("Nama part tidak boleh kosong!\n");
            continue;
        }
        break;
    }

    if (!baca_int_valid("Masukkan stok awal   : ", 0, MAX_STOK, &baru.stok)) {
        return;
    }

    if (!baca_int64_valid("Masukkan harga satuan: ", 1, &baru.harga_satuan)) {
        return;
    }

    baru.is_active = 1;

    FILE *fp = fopen(FILE_SUKU_CADANG, "ab");
    if (fp == NULL) {
        printf("Error: gagal membuka file '%s'!\n", FILE_SUKU_CADANG);
        return;
    }

    if (fwrite(&baru, sizeof(SukuCadang), 1, fp) != 1) {
        printf("Error: gagal menyimpan data suku cadang!\n");
        fclose(fp);
        return;
    }

    fclose(fp);
    printf("Suku cadang '%s - %s' berhasil ditambahkan.\n", baru.kode_part, baru.nama_part);
}

static void cetak_header_tabel(void) {
    printf("%-15s | %-30s | %-8s | %-15s\n", "KODE PART", "NAMA PART", "STOK", "HARGA SATUAN");
    printf("-----------------------------------------------------------------------------\n");
}

static void cetak_baris_part(const SukuCadang *part) {
    printf("%-15s | %-30s | %-8d | Rp %-12lld\n",
           part->kode_part,
           part->nama_part,
           part->stok,
           (long long)part->harga_satuan);
}

void tampil_suku_cadang(void) {
    FILE *fp = fopen(FILE_SUKU_CADANG, "rb");
    if (fp == NULL) {
        printf("\nBelum ada data suku cadang.\n");
        return;
    }

    printf("\n--- Daftar Suku Cadang Aktif ---\n");
    cetak_header_tabel();

    int ada = 0;
    SukuCadang temp;
    while (fread(&temp, sizeof(SukuCadang), 1, fp) == 1) {
        if (temp.is_active == 1) {
            cetak_baris_part(&temp);
            ada = 1;
        }
    }

    if (!ada) {
        printf("Belum ada suku cadang yang aktif.\n");
    }

    fclose(fp);
}

void cari_tampil_suku_cadang(void) {
    char keyword[51];
    if (!baca_baris("\nMasukkan kode atau nama suku cadang yang dicari: ", keyword, sizeof(keyword))) {
        return;
    }
    if (strlen(keyword) == 0) {
        printf("Kata kunci pencarian tidak boleh kosong!\n");
        return;
    }

    FILE *fp = fopen(FILE_SUKU_CADANG, "rb");
    if (fp == NULL) {
        printf("Belum ada data suku cadang.\n");
        return;
    }

    printf("\n--- Hasil Pencarian: '%s' ---\n", keyword);
    cetak_header_tabel();

    int ketemu = 0;
    SukuCadang temp;
    while (fread(&temp, sizeof(SukuCadang), 1, fp) == 1) {
        if (temp.is_active == 1 &&
            (mengandung_kata_kunci(temp.kode_part, keyword) ||
             mengandung_kata_kunci(temp.nama_part, keyword))) {
            cetak_baris_part(&temp);
            ketemu = 1;
        }
    }

    if (!ketemu) {
        printf("Suku cadang tidak ditemukan.\n");
    }

    fclose(fp);
}

static int update_nama_harga_part(const char *kode_part, const char *nama_baru, int64_t harga_baru) {
    FILE *fp = fopen(FILE_SUKU_CADANG, "r+b");
    if (fp == NULL) {
        return 0;
    }

    SukuCadang temp;
    while (fread(&temp, sizeof(SukuCadang), 1, fp) == 1) {
        if (temp.is_active == 1 && strcmp(temp.kode_part, kode_part) == 0) {
            if (nama_baru != NULL) {
                strncpy(temp.nama_part, nama_baru, sizeof(temp.nama_part) - 1);
                temp.nama_part[sizeof(temp.nama_part) - 1] = '\0';
            }
            if (harga_baru > 0) {
                temp.harga_satuan = harga_baru;
            }
            fseek(fp, -(long)sizeof(SukuCadang), SEEK_CUR);
            size_t written = fwrite(&temp, sizeof(SukuCadang), 1, fp);
            fclose(fp);
            return written == 1;
        }
    }

    fclose(fp);
    return 0;
}

void update_suku_cadang(void) {
    tampil_suku_cadang();

    char target_kode[16];
    if (!baca_kode_part_input("\nMasukkan kode part yang ingin diupdate: ", target_kode, sizeof(target_kode))) {
        return;
    }

    SukuCadang part;
    if (!cari_suku_cadang(target_kode, &part)) {
        printf("Suku cadang dengan kode '%s' tidak ditemukan atau tidak aktif.\n", target_kode);
        return;
    }

    int pilihan;
    do {
        if (!cari_suku_cadang(target_kode, &part)) {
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

        if (!baca_int_valid("Pilih bagian yang ingin diupdate: ", 0, 5, &pilihan)) {
            return;
        }

        switch (pilihan) {
            case 1: {
                char nama_baru[51];
                while (1) {
                    if (!baca_baris("Masukkan nama part baru: ", nama_baru, sizeof(nama_baru))) {
                        return;
                    }
                    if (strlen(nama_baru) == 0) {
                        printf("Nama part tidak boleh kosong!\n");
                        continue;
                    }
                    break;
                }
                if (update_nama_harga_part(target_kode, nama_baru, 0)) {
                    printf("Nama part berhasil diperbarui.\n");
                } else {
                    printf("Gagal memperbarui nama part.\n");
                }
                break;
            }
            case 2: {
                int64_t harga_baru;
                if (!baca_int64_valid("Masukkan harga satuan baru: ", 1, &harga_baru)) {
                    return;
                }
                if (update_nama_harga_part(target_kode, NULL, harga_baru)) {
                    printf("Harga satuan berhasil diperbarui.\n");
                } else {
                    printf("Gagal memperbarui harga satuan.\n");
                }
                break;
            }
            case 3: {
                int jumlah_tambah;
                if (!baca_int_valid("Masukkan jumlah stok tambahan: ", 1, MAX_STOK, &jumlah_tambah)) {
                    return;
                }
                if (tambah_stok_part(target_kode, jumlah_tambah)) {
                    printf("Stok berhasil ditambah (+%d).\n", jumlah_tambah);
                } else {
                    printf("Gagal menambah stok (melebihi batas kapasitas).\n");
                }
                break;
            }
            case 4: {
                if (part.stok == 0) {
                    printf("Stok saat ini sudah 0, tidak dapat dikurangi!\n");
                    break;
                }
                int jumlah_kurang;
                if (!baca_int_valid("Masukkan jumlah pengurangan stok: ", 1, MAX_STOK, &jumlah_kurang)) {
                    return;
                }
                if (kurangi_stok_part(target_kode, jumlah_kurang)) {
                    printf("Stok berhasil dikurangi (-%d).\n", jumlah_kurang);
                } else {
                    printf("Gagal: pengurangan melebihi stok tersedia (%d), stok tidak boleh negatif!\n",
                           part.stok);
                }
                break;
            }
            case 5: {
                int stok_baru;
                if (!baca_int_valid("Masukkan jumlah stok baru (>= 0): ", 0, MAX_STOK, &stok_baru)) {
                    return;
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
        }
    } while (pilihan != 0);
}

void hapus_suku_cadang(void) {
    tampil_suku_cadang();

    char target_kode[16];
    if (!baca_kode_part_input("\nMasukkan kode part yang ingin dinonaktifkan: ", target_kode, sizeof(target_kode))) {
        return;
    }

    SukuCadang part;
    if (!cari_suku_cadang(target_kode, &part)) {
        printf("Suku cadang dengan kode '%s' tidak ditemukan atau sudah nonaktif.\n", target_kode);
        return;
    }

    char konfirmasi[16];
    printf("Yakin ingin menonaktifkan '%s - %s'? (y/n): ", part.kode_part, part.nama_part);
    if (!baca_baris("", konfirmasi, sizeof(konfirmasi))) {
        return;
    }
    if (ke_huruf_kecil(konfirmasi[0]) != 'y') {
        printf("Penghapusan dibatalkan.\n");
        return;
    }

    FILE *fp = fopen(FILE_SUKU_CADANG, "r+b");
    if (fp == NULL) {
        printf("Error: gagal membuka file '%s'!\n", FILE_SUKU_CADANG);
        return;
    }

    int found = 0;
    SukuCadang temp;
    while (fread(&temp, sizeof(SukuCadang), 1, fp) == 1) {
        if (temp.is_active == 1 && strcmp(temp.kode_part, target_kode) == 0) {
            temp.is_active = 0;
            fseek(fp, -(long)sizeof(SukuCadang), SEEK_CUR);
            if (fwrite(&temp, sizeof(SukuCadang), 1, fp) == 1) {
                found = 1;
            }
            break;
        }
    }

    fclose(fp);

    if (found) {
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

        if (!baca_int_valid("Masukkan pilihan: ", 0, 5, &pilihan)) {
            return;
        }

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
        }
    } while (pilihan != 0);
}
