# Rancangan Program

## 1. Alur Program (Flowchart)

![Flowchart alur program](flowchart.drawio.png)

Program menampilkan menu utama secara berulang dan membaca pilihan pengguna dengan `bacaAngka()`. Setiap pilihan (1 sampai 6) memanggil satu fungsi utama, sedangkan pilihan yang tidak valid (termasuk huruf) menampilkan pesan kesalahan lalu kembali ke menu. Perulangan berhenti hanya ketika pengguna memilih 0 (Keluar).

## 2. Rancangan Struct

Program memakai dua struct dalam array statis karena ada dua entitas berbeda yang saling berkaitan: **produk** yang dijual dan **pesanan** yang dibuat pelanggan. Pesanan menyimpan `idProduk` untuk menunjuk ke produk yang dipesan. Satu pesanan hanya berisi satu produk.

```c
#define MAX_PRODUK 20
#define MAX_PESANAN 50

typedef struct {
    int idProduk;           // unik, dibuat otomatis (nProduk + 1)
    char namaProduk[30];    // tidak boleh kosong
    char satuanProduk[15];  // hanya boleh: pcs, lembar, meter
    int hargaProduk;        // harga per satuan, harus > 0
    int jumlahDipesan;      // berapa kali produk ini masuk ke catatan pesanan (kunci sorting)
} Produk;

typedef struct {
    int idPesanan;          // unik, dibuat otomatis (mulai 1001, lalu +1)
    char namaPelanggan[30]; // tidak boleh kosong
    int idProduk;           // harus ada di data produk
    int jumlahPesanan;      // banyaknya satuan yang dipesan (misal 10 pcs), harus > 0
    int totalHargaPesanan;  // hasil hitung: hargaProduk x jumlahPesanan
    int statusPesanan;      // 0 = Menunggu dibuat, 1 = Siap diambil
} Pesanan;

Produk produk[MAX_PRODUK];
Pesanan pesanan[MAX_PESANAN];
int nProduk = 0;
int nPesanan = 0;
```

Perbedaan dua atribut yang mirip:

- `jumlahPesanan` (di `Pesanan`) adalah banyaknya satuan yang dibeli dalam satu pesanan, misalnya 10 pcs stiker.
- `jumlahDipesan` (di `Produk`) adalah banyaknya catatan pesanan yang memuat produk itu. Contoh: dari 5 catatan pesanan, 3 di antaranya memesan stiker, maka `jumlahDipesan` stiker bernilai 3. Nilai ini dipakai untuk menentukan produk terlaris.

## 3. Logika Pengolahan Data

- **Total harga pesanan:** `totalHargaPesanan = hargaProduk x jumlahPesanan`, dihitung otomatis di `tambahPesanan()` saat pesanan ditambahkan. Harga diambil dari array `produk` lewat indeks hasil `cariIndexProduk()`, sehingga pemilik tidak perlu mengingat harga.
- **Frekuensi produk dipesan:** setiap pesanan baru menambah `jumlahDipesan` produk terkait sebanyak 1 (`produk[idxProduk].jumlahDipesan++`). Yang dihitung adalah banyaknya catatan pesanan, bukan jumlah satuan, sehingga adil untuk produk dengan harga dan satuan berbeda.
- **Rekapitulasi pesanan (menu 3):** pada `tampilkanDataPesanan()`, satu perulangan dari indeks 0 sampai `nPesanan - 1` menjumlahkan `totalHargaPesanan` setiap pesanan menjadi **total omzet**, dan menghitung jumlah pesanan berstatus 0 (Menunggu dibuat) dan berstatus 1 (Siap diambil).
- **Produk terlaris (menu 5):** array `produk` diurutkan berdasarkan `jumlahDipesan`, lalu ditampilkan sebagai peringkat lengkap dengan satuan dan harga satuan.
- **Status pesanan:** `statusPesanan` bernilai 0 untuk pesanan baru. Nilainya diubah oleh `ubahStatusPesanan()`, dan diterjemahkan menjadi teks oleh `namaStatus()`. Pemisahan hitungan status 0 dan 1 terjadi di `if (pesanan[i].statusPesanan == 0)` pada perulangan rekapitulasi menu 3.

## 4. Daftar Fungsi

**Fungsi utama**

| No | Nama fungsi | Tanggung jawab |
| :--- | :--- | :--- |
| 1 | `tambahProduk()` | Input produk baru; menolak jika kapasitas penuh, nama kosong, satuan di luar pcs/lembar/meter, atau harga <= 0; mengisi `idProduk` otomatis dan `jumlahDipesan` = 0 |
| 2 | `tambahPesanan()` | Menampilkan daftar produk, memilih produk lewat id, input nama pelanggan dan jumlah; menolak jika belum ada produk, kapasitas penuh, id produk tidak ada, nama kosong, atau jumlah <= 0; menghitung total, mengisi `idPesanan` otomatis, menaikkan `jumlahDipesan` |
| 3 | `tampilkanDataPesanan()` | Menampilkan semua pesanan beserta statusnya, lalu rekapitulasi jumlah pesanan per status dan total omzet; memberi pesan jika belum ada pesanan |
| 4 | `ubahStatusPesanan()` | Mencari pesanan berdasarkan id, lalu mengubah status menjadi 0 atau 1; menolak jika id tidak ditemukan atau status di luar 0 dan 1 |
| 5 | `sortingProdukTerlaris()` | **Sorting:** mengurutkan array produk berdasarkan `jumlahDipesan` dari terbesar ke terkecil dengan Insertion Sort, lalu menampilkan peringkat |
| 6 | `searchingPesananPelanggan()` | **Searching:** mencari pesanan berdasarkan nama pelanggan (sebagian nama, tidak membedakan huruf besar dan kecil) dengan Sequential Search; memberi pesan jika tidak ditemukan |

**Fungsi pembantu**

| No | Nama fungsi | Tanggung jawab |
| :--- | :--- | :--- |
| 7 | `bacaAngka()` | Membaca satu baris input dan mengubahnya menjadi angka; mengembalikan -1 jika bukan angka (validasi input angka) |
| 8 | `bacaTeks()` | Membaca teks berspasi dengan `fgets` dan menghapus karakter newline |
| 9 | `cariIndexProduk()` | Mencari posisi produk di array berdasarkan `idProduk`; mengembalikan -1 jika tidak ada. Dibutuhkan karena sorting mengubah posisi produk, sedangkan id tetap melekat di struct |
| 10 | `keHurufKecil()` | Mengubah teks menjadi huruf kecil agar pencarian tidak membedakan huruf besar dan kecil |
| 11 | `namaStatus()` | Mengubah angka status menjadi teks ("Menunggu dibuat" atau "Siap diambil") |
| 12 | `tampilkanDaftarPesanan()` | Mencetak satu baris pesanan; dipakai bersama oleh menu 3 dan menu 6 agar format tampilan sama |
| 13 | `dataDummy()` | Mengisi 5 data produk awal dan 5 data pesanan contoh ke dalam array saat program pertama kali dijalankan agar seluruh fitur (tampil, ubah status, sorting, dan searching) dapat langsung diuji |

## 5. Pilihan Algoritma Sorting dan Searching

- **Sorting:** Insertion Sort, berdasarkan `jumlahDipesan` dari terbanyak ke tersedikit, pada array `produk`. Alasan: yang diurutkan adalah banyaknya catatan pesanan, bukan harga atau jumlah satuan, sehingga adil untuk produk dengan harga dan satuan berbeda, dan hasilnya menunjukkan produk terlaris. Jumlah data kecil (maksimal 20) dan cara kerjanya mudah dijelaskan, seperti menyusun kartu di tangan. Karena posisi produk berubah setelah diurutkan, hubungan pesanan ke produk dijaga lewat `cariIndexProduk()` yang mencari berdasarkan `idProduk`, bukan berdasarkan posisi.

- **Searching:** Sequential Search, berdasarkan nama pelanggan, pada array `pesanan`. Alasan: nama pelanggan tidak terurut, sedangkan Binary Search mengharuskan data diurutkan lebih dulu berdasarkan nama. Pencarian memeriksa pesanan satu per satu dari indeks 0 sampai `nPesanan - 1`, mencocokkan sebagian nama dengan `strstr()` setelah keduanya diubah menjadi huruf kecil, dan menampilkan semua pesanan yang cocok.

## 6. Satu Kendala dan Upaya Perbaikan

- **Kendala:** Kesulitan memahami cara kerja array of struct dan cara menghubungkan data antara `struct Produk` dan `struct Pesanan`, contohnya saat mengambil harga satuan produk dari array `produk[]` untuk menghitung `totalHargaPesanan` di array `pesanan[]` tanpa tertukar indeksnya.
- **Upaya perbaikan:** Mempelajari cara kerja relasi data melalui atribut penghubung (`idProduk`), membuat fungsi pembantu `cariIndexProduk()` untuk mencari posisi indeks produk secara aman, serta menampung input jumlah pesanan ke variabel sementara terlebih dahulu sebelum dimasukkan ke `struct Pesanan`. Hasilnya, pengambilan harga dan perhitungan total berjalan akurat.