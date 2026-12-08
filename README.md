# Sistem Manajemen Pemesanan Produk Percetakan

**Nama:** Muhammad Fakhri Abiyyu Earlyansyah  
**NIM:** 2600564  
**Kelas:** Mekatronika dan Kecerdasan Buatan 1A

## 1. Ringkasan Masalah, Calon Pengguna, Solusi, dan Batasan

- **Ringkasan Masalah:** Pencatatan pesanan produk percetakan yang masih dilakukan secara manual menggunakan tulisan tangan dilembaran kertas sering kali catatan terselip atau hilang di meja kerja saat pesanan ramai, dan pemilik sering kesulitan mengingat harga satuan tiap produk yang memiliki satuan berbeda-beda sehingga pengecekan memakan banyak waktu.
- **Calon Pengguna:** Pemilik usaha percetakan skala kecil hingga menengah yang mengelola daftar produk dan pencatatan pesanan pelanggan sehari-hari.
- **Solusi:** Aplikasi terminal berbasis bahasa C (`src/main.c`) yang mencatat daftar produk dan transaksi pesanan secara terstruktur, mengambil harga satuan serta menghitung total harga secara otomatis, menampilkan rekapitulasi jumlah pesanan per status dan total omzet, mengubah status pengerjaan pesanan, mengurutkan produk terlaris (*Insertion Sort*), serta mencari riwayat pesanan pelanggan (*Sequential Search*).
- **Batasan:** Kapasitas penyimpanan maksimum `20` data produk (`MAX_PRODUK = 20`) dan `50` data pesanan (`MAX_PESANAN = 50`) menggunakan array statis di memori selama sesi program berjalan tanpa antarmuka grafis (GUI), pencatatan stok bahan baku, maupun penyimpanan permanen ke berkas eksternal.

## 2. Daftar Fitur dan Pemetaan Konsep

### A. Daftar Fitur

1. **Tambah Produk (Menu 1):** Menambahkan data produk baru (maksimal 20 produk) lengkap dengan validasi nama tidak kosong, validasi satuan (`pcs`, `lembar`, atau `meter`) menggunakan perulangan `while`, harga satuan lebih dari `0`, serta pembuatan `idProduk` otomatis.
2. **Tambah Pesanan (Menu 2):** Menampilkan daftar produk tersedia, memvalidasi `idProduk`, mencatat nama pelanggan dan jumlah pesanan, menghitung `totalHargaPesanan` otomatis (`jumlahPesanan x hargaProduk`), membuat `idPesanan` otomatis mulai dari `1001`, menetapkan status awal `Menunggu dibuat` (`0`), serta menaikkan frekuensi `jumlahDipesan` pada produk terkait.
3. **Tampilkan Daftar Pesanan & Rekapitulasi (Menu 3):** Menampilkan seluruh tabel pesanan beserta rekapitulasi total pesanan, jumlah pesanan berstatus `Menunggu dibuat`, jumlah pesanan berstatus `Siap diambil`, dan total omzet keseluruhan.
4. **Ubah Status Pesanan (Menu 4):** Mencari pesanan berdasarkan `idPesanan` dan memperbarui status pengerjaan menjadi `0` (*Menunggu dibuat*) atau `1` (*Siap diambil*).
5. **Tampilkan Produk Terlaris (Menu 5):** Mengurutkan daftar produk dari frekuensi pemesanan (`jumlahDipesan`) terbanyak ke tersedikit menggunakan algoritma *Insertion Sort* dan langsung menampilkan peringkatnya.
6. **Cari Data Pesanan Pelanggan (Menu 6):** Mencari seluruh pesanan berdasarkan nama pelanggan (mendukung sebagian nama dan tidak peka huruf besar/kecil) menggunakan algoritma *Sequential Search*.
7. **Keluar (Menu 0):** Mengakhiri sesi program dengan normal.

### B. Pemetaan Konsep

| Konsep | Implementasi / Nama | Lokasi Fungsi / Berkas |
| :--- | :--- | :--- |
| **Fungsi** | `main`, `bacaAngka`, `bacaTeks`, `cariIndexProduk`, `keHurufKecil`, `namaStatus`, `tampilkanDaftarPesanan`, `dataDummy`, `tambahProduk`, `tambahPesanan`, `tampilkanDataPesanan`, `ubahStatusPesanan`, `sortingProdukTerlaris`, `searchingPesananPelanggan` | `src/main.c` |
| **Array of Struct** | `Produk produk[MAX_PRODUK]` (`MAX_PRODUK = 20`) dan `Pesanan pesanan[MAX_PESANAN]` (`MAX_PESANAN = 50`) | `src/main.c` |
| **Sorting** | *Insertion Sort* (`sortingProdukTerlaris`, mengurutkan berdasarkan `jumlahDipesan` menurun) | `src/main.c` |
| **Searching** | *Sequential Search* (`searchingPesananPelanggan`, mencari berdasarkan `namaPelanggan` secara *case-insensitive*) | `src/main.c` |

## 3. Compiler / Lingkungan Pengujian, Kompilasi, Cara Menjalankan, dan Contoh Penggunaan

### Compiler / Lingkungan Pengujian

- **Bahasa Pemrograman:** C
- **Compiler:** GCC (MinGW / GNU Compiler Collection)
- **Lingkungan Pengujian:** Terminal Windows (PowerShell) & Visual Studio Code
- **Berkas Utama:** `src/main.c`

### Perintah Kompilasi
Buka terminal pada folder utama proyek, lalu jalankan perintah berikut:

```powershell
gcc src/main.c -o program.exe -Wall -Wextra

```

### Cara Menjalankan

Setelah proses kompilasi berhasil, jalankan program melalui terminal dengan perintah:

```powershell
.\program.exe

```

### Contoh Penggunaan

```text
===================================================
       SISTEM MANAJEMEN PESANAN PERCETAKAN         
 [INFO] 5 produk dan 5 pesanan awal telah dimuat.
===================================================

-- Pilih Menu --
1. Tambah Produk
2. Tambah Pesanan
3. Tampilkan Daftar Pesanan
4. Ubah Status Pesanan
5. Tampilkan Produk Terlaris
6. Cari Data Pesanan Pelanggan
0. Keluar
---------------------------------
Pilih Menu (Masukkan angka range 0-6): 6

=== CARI PESANAN PELANGGAN ===
Masukkan nama pelanggan yang ingin dicari: bud

Hasil pencarian untuk 'bud':
ID    Pelanggan       Produk           Jumlah       Harga Satuan  Total Harga    Status
-----------------------------------------------------------------------------------------------
1001  Budi Santoso    Stiker Vinyl     10 pcs       Rp 5000       Rp 50000       Siap diambil
1004  Budi Santoso    Kartu Nama       2 pcs        Rp 35000      Rp 70000       Siap diambil
-----------------------------------------------------------------------------------------------
[BERHASIL] Ditemukan 2 pesanan untuk kata kunci 'bud'.
```

## 4. Dokumen Proyek dan Link Video Presentasi

### Dokumen Proyek

- [Usulan Masalah](docs/usulan-masalah.md)
- [Rancangan Program](docs/rancangan.md)
- [Laporan Tugas Akhir](docs/laporan.md)
- [Hasil Pengujian](docs/pengujian.md)
- [Catatan Proses](docs/catatan-proses.md)
- [Pernyataan Penggunaan AI](docs/penggunaan-ai.md)

### Link Video Presentasi

- [Video Presentasi: Sistem Manajemen Pemesanan Produk Percetakan](https://youtu.be/PzBiHUPeVYw)

## 5. Keterbatasan Program dan Sumber Pustaka / Kode

### Keterbatasan Program

- Aplikasi berjalan melalui antarmuka terminal (CLI) tanpa antarmuka grafis (GUI), koneksi internet, basis data eksternal, penyimpanan permanen ke berkas, maupun pencetakan struk nota fisik.
- Data disimpan sementara di memori (`array of struct` berkapasitas maksimal `20` produk dan `50` pesanan) selama program berjalan dan akan kembali ke data awal (`dataDummy()`) saat program dijalankan ulang.
- Satu transaksi pesanan hanya mencatat satu jenis produk, dan program tidak mencakup fitur hapus data maupun edit data selain status pesanan.
- Pembacaan input pada bacaTeks() dan bacaAngka() mengandalkan fgets() berdasarkan ukuran array penampung tanpa mekanisme pengosongan sisa karakter (flushing) pada stdin. Apabila masukan pengguna melebihi batas panjang karakter yang ditentukan, sisa karakter di buffer akan terbawa masuk ke proses pembacaan input selanjutnya.
### Sumber Pustaka / Kode yang Digunakan

- `<stdio.h>`, `<string.h>`, `<ctype.h>` (pustaka standar bahasa C untuk operasi input/output, manipulasi string, dan konversi karakter).
- *Compiler* GCC (MinGW) untuk kompilasi dan pengujian program di terminal.
- Seluruh sumber referensi belajar dan bantuan AI dicantumkan pada berkas [docs/penggunaan-ai.md](docs/penggunaan-ai.md).