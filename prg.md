# Sistem Pengelolaan Bengkel Motor

Kelompok 7, Teknologi Rekayasa Perangkat Lunak, Politeknik Astra (2026)
Mata kuliah: Algoritma dan Dasar Pemrograman

- Ade Zaidan Althaf (0920260003)
- Giovanni Alexander Ruhut Harnoko (0920260032)
- Iffat Fakhir (0920260038)

> Tanda **[ASUMSI]** berarti tidak ada di proposal dan perlu disepakati tim.

## 1. Ringkasan

Aplikasi console untuk mengelola layanan servis, reservasi, penjualan suku cadang, pembayaran, dan laporan bengkel motor. Ada tiga peran: Admin, Kasir, dan Montir.

## 2. Teknologi

- Bahasa C (C11), CLion, CMake, Windows **[ASUMSI]**
- Library: `stdio.h`, `string.h`, `conio.h`, `windows.h`, `time.h` (tanggal dan jam)
- Penyimpanan: file biner `.dat` saja, tanpa database
- UI: sidebar, warna ANSI, navigasi panah dan Enter, password tampil `*`, logo ASCII (disimpan di dalam kode)

## 3. Peran dan Hak Akses

| No | Fitur | Admin | Montir | Kasir |
|----|-------|:-----:|:------:|:-----:|
| 1 | Login dan logout | ✓ | ✓ | ✓ |
| 2 | Dashboard | ✓ | ✓ | ✓ |
| 3 | Katalog layanan bengkel | ✓ | - | ✓ |
| 4 | Pendaftaran servis (walk-in dan reservasi), assign montir | - | - | ✓ |
| 5 | Pembelian suku cadang tanpa servis | - | - | ✓ |
| 6 | Kelola dan pembatalan reservasi | - | - | ✓ |
| 7 | Pemrosesan servis, catat pemakaian suku cadang | - | ✓ | - |
| 8 | Pembayaran dan laporan keuangan | ✓ | - | ✓ |
| 9 | Riwayat transaksi dan servis | ✓ | ✓ | ✓ |
| 10 | Pengelolaan stok suku cadang | ✓ | - | - |
| 11 | Pengelolaan layanan | ✓ | - | - |
| 12 | Pengelolaan pengguna | ✓ | - | - |

- **Admin:** mengelola data master (layanan, suku cadang, akun), memantau servis, reservasi, dan transaksi (lewat Riwayat, tanpa membatalkan), koreksi data terbatas, merekap laporan keuangan.
- **Kasir:** mendaftarkan servis, assign montir, menjual suku cadang, membatalkan reservasi, memproses pembayaran, merekap transaksi harian.
- **Montir:** melihat tugas miliknya, mencatat pemeriksaan dan suku cadang, memperbarui status, melihat riwayat tugasnya.

## 4. Alur dan Aturan Bisnis

### 4.1 Pendaftaran servis (Kasir)

1. Input: nama pelanggan, nomor telepon, nomor polisi, jenis layanan, keluhan, tanggal dan jam servis.
2. Tentukan jenis:
   - **Walk-in:** langsung dikerjakan selama slot tersedia.
   - **Reservasi:** jam lain, esok hari, atau saat slot berjalan penuh.
3. Validasi:
   - Semua data terisi.
   - Reservasi minimal 1 jam sebelum jadwal.
   - Pendaftaran (walk-in dan reservasi) hanya diterima sejak jam buka sampai pukul 17.00 WIB.
   - Jam buka dan jumlah slot tiap layanan diinput oleh Admin.
   - Slot layanan masih tersedia (tanpa durasi, berdasarkan status):
      - Walk-in: slot terpakai oleh servis layanan itu yang sudah waktunya dan belum selesai (`MENUNGGU_DIPROSES` atau `DIPROSES`).
      - Reservasi: dihitung dari servis aktif pada layanan, tanggal, dan jam yang sama **[ASUMSI]**.
      - Slot kosong lagi saat status menjadi `MENUNGGU_PEMBAYARAN` atau `DIBATALKAN`.
4. Jika gagal, tampilkan pesan agar data diperbaiki atau pilih jadwal lain.
5. Kasir memilih montir yang jadwalnya tidak bentrok.
6. Identitas kasir dicatat otomatis, status awal `MENUNGGU_DIPROSES`, data masuk ke daftar tugas montir.

### 4.2 Pembelian suku cadang tanpa servis (Kasir)

1. Catat item dan jumlah, lalu cek stok.
2. Stok cukup: simpan transaksi, kurangi stok, lanjut ke pembayaran.
3. Stok kurang atau habis: tampilkan peringatan, kasir mengubah jumlah atau membatalkan item.
4. Jika penjualan batal sebelum dibayar, stok dikembalikan.

### 4.3 Pemrosesan servis (Montir)

1. Lihat daftar tugas, pilih satu, ubah status ke `DIPROSES`.
2. Jika perlu suku cadang, catat item dan jumlah.
3. Stok cukup: kurangi stok, biaya masuk ke tagihan.
4. Stok kurang atau habis: konfirmasi ke pelanggan, lalu input suku cadang lagi tanpa item yang habis. Jika tidak ada pengganti, servis lanjut tanpa suku cadang tersebut.
5. Setelah selesai, ubah status ke `MENUNGGU_PEMBAYARAN`.

### 4.4 Pembayaran (Kasir)

1. Pilih tagihan. Sistem menjumlahkan biaya layanan dan suku cadang.
2. Pelanggan membayar penuh. Jika kurang, tampilkan pesan dan status tetap.
3. Jika cukup, hitung kembalian **[ASUMSI]**, konfirmasi, ubah status ke `LUNAS`.
4. Catat transaksi keuangan dan simpan riwayat.

### 4.5 Pembatalan reservasi (Kasir)

- Hanya untuk **reservasi** (bukan walk-in) berstatus `MENUNGGU_DIPROSES`.
- Alasan: konfirmasi pelanggan sebelum jadwal, atau terlambat lebih dari 15 menit.
- Alasan wajib diisi.
- Data **tidak dihapus**. Status menjadi `DIBATALKAN`, alasan dan kasir dicatat.
- Slot dan jadwal montir dibebaskan.

## 5. Status Servis

```
MENUNGGU_DIPROSES -> DIPROSES -> MENUNGGU_PEMBAYARAN -> LUNAS
        |
        +-> DIBATALKAN   (khusus reservasi)
```

**[ASUMSI]** Proposal menandai status lunas masih perlu diperbaiki. Usulan: `MENUNGGU_PEMBAYARAN` berarti servis selesai tetapi belum dibayar, dan `LUNAS` berarti sudah dibayar. Pembelian tanpa servis hanya memakai dua status ini.

## 6. Data

Nama file mengikuti tabel di ERD dan PDM.

| File | untuk |
|------|-------|
| `karyawan.dat` | Karyawan |
| `layanan.dat` | Layanan |
| `suku_cadang.dat` | Suku_cadang |
| `servis.dat` | Servis |
| `detail_servis_suku_cadang.dat` | detail_servis_suku_cadang |
| `penjualan_part.dat` | Penjualan_part |
| `detail_penjualan_part.dat` | detail_penjualan_part |
| `pengaturan.dat` | jam buka (tidak ada di ERD) |

## 7. Halaman per Peran

| Peran | Menu sidebar |
|-------|--------------|
| Admin | Dashboard, Katalog, Pembayaran dan Laporan, Riwayat, Sparepart, Layanan, Pengguna, Logout |
| Kasir | Dashboard, Katalog, Daftar Servis, Jual Sparepart, Reservasi, Pembayaran dan Laporan, Riwayat, Logout |
| Montir | Dashboard, Tugas Saya, Riwayat, Logout |

**[ASUMSI]** Isi dashboard: Admin melihat pendapatan hari ini dan stok menipis. Kasir melihat servis hari ini dan tagihan belum lunas. Montir melihat jumlah tugas menunggu dan diproses.

## 8. Struktur Projek

```
bengkel/
├── CMakeLists.txt
├── main.c
├── ui/        ui.h, ui.c
├── auth/      auth.h, auth.c
├── role/      admin, kasir, montir             (.h dan .c)
├── fitur/     dashboard, servis, penjualan, pembayaran,
│              riwayat, laporan, sparepart, layanan, user  (.h dan .c)
└── data/      file .dat
```

- `role/` hanya mengatur menu, logika ada di `fitur/`.
- Setiap `.c` baru didaftarkan di `CMakeLists.txt`.
- Working directory di CLion diarahkan ke folder `bengkel`.

## 9. Urutan Pengerjaan

1. `ui` dan `auth`
2. Data master: pengguna, layanan, sparepart
3. Pendaftaran servis dan assign montir
4. Pemrosesan servis oleh montir
5. Pembayaran dan penjualan sparepart
6. Pembatalan, riwayat, laporan
7. Dashboard dan pengujian

## 10. Kriteria Uji

- Login salah ditolak, dan setiap peran hanya melihat menunya sendiri.
- Stok tidak pernah menjadi minus.
- Reservasi kurang dari 1 jam atau saat slot penuh ditolak.
- Montir tidak bisa mendapat dua tugas pada waktu yang sama.
- Montir hanya melihat tugas miliknya.
- Pembayaran kurang tidak mengubah status.
- Servis berstatus `DIPROSES` atau sesudahnya tidak bisa dibatalkan.
- Data tetap ada setelah program ditutup dan dibuka lagi.

## 11. Hal yang Belum Diputuskan

- "Koreksi data terbatas" oleh Admin mencakup apa saja?