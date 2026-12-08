# Laporan Akhir: Sistem Manajemen Pemesanan Produk Percetakan

**Nama / Kelas:** Muhammad Fakhri Abiyyu Earlyansyah / MKB-1A

## 1. Analisis Masalah
Pengguna yang dituju adalah pemilik usaha percetakan skala kecil hingga menengah yang masih mengelola catatan pemesanan produk secara manual.

Masalah yang terjadi adalah pencatatan pesanan di buku atau lembaran kertas dilakukan tanpa urutan yang teratur. Ketika kondisi pesanan sedang ramai, catatan rentan terselip di antara tumpukan barang, dan pemilik sering kesulitan mengingat harga satuan setiap produk yang dijual. Akibatnya, untuk mengecek harga atau status pesanan seorang pelanggan, pemilik harus membuka lembaran catatan satu per satu sehingga memakan banyak waktu.

## 2. Bukti Empathize
Bukti diperoleh dari pengalaman langsung penulis saat bekerja di usaha percetakan tersebut:
- **Cara pencatatan saat ini:** Detail pesanan pelanggan dicatat secara manual menggunakan tulisan tangan pada lembaran kertas yang diletakkan di atas meja kerja.
- **Kendala di lapangan:** Saat jumlah pesanan meningkat, kertas catatan mudah tertumpuk atau hilang. Selain itu, variasi produk dengan satuan yang berbeda-beda membuat pemilik sering lupa harga satuan masing-masing produk sehingga harus mengecek daftar harga berulang kali.
- **Kebutuhan utama:** Pemilik membutuhkan alat bantu pencatatan yang rapi, menghitung total harga otomatis berdasarkan produk yang dipilih, memantau status pengerjaan pesanan, serta memudahkan pencarian pesanan pelanggan tanpa membuka catatan satu per satu.

## 3. Solusi dan Batasan
**Solusi:** Dibangun program terminal berbahasa C (`src/main.c`) bernama **Sistem Manajemen Pemesanan Produk Percetakan**. Program ini mengolah daftar produk produk dan catatan pesanan pelanggan menggunakan dua struktur data yang saling terhubung melalui `idProduk`.

**Informasi yang dihasilkan:**
- Daftar produk beserta satuan (`pcs`, `lembar`, `meter`) dan harga satuan yang langsung diambil otomatis saat mencatat pesanan.
- Daftar seluruh pesanan lengkap dengan total harga otomatis (`jumlahPesanan x hargaProduk`) dan status pengerjaan (`Menunggu dibuat` atau `Siap diambil`).
- Rekapitulasi total pesanan, jumlah pesanan berdasarkan masing-masing status, serta total omzet keseluruhan.
- Peringkat produk terlaris berdasarkan frekuensi pemesanan dan hasil pencarian pesanan berdasarkan nama pelanggan.

**Batasan:**
- Program berjalan melalui terminal (CLI) tanpa antarmuka grafis (GUI) dan tanpa penyimpanan basis data permanen, sehingga data hanya tersimpan di memori selama sesi program berjalan.
- Tidak mencakup fitur pembayaran langsung, cetak struk nota fisik, maupun pengubahan/penghapusan data pesanan yang sudah masuk.
- Program tidak mencatat jumlah stok bahan baku secara pasti karena di lapangan ketersediaan bahan hanya diperkirakan secara manual oleh pemilik sesuai satuan tiap produk.
- Kapasitas penyimpanan dibatasi maksimal `20` data produk (`MAX_PRODUK`) dan `50` data pesanan (`MAX_PESANAN`), dengan satu catatan pesanan memuat satu jenis produk.

## 4. Algoritma Program
Alur lengkap program tercantum pada diagram alur di `docs/rancangan.md`. Secara garis besar, cara kerja program terbagi menjadi beberapa tahap berikut:
- **Inisialisasi data awal:** Saat dijalankan, `main()` memanggil `dataDummy()` untuk mengisi 5 produk contoh (`ID 1–5`) dan 5 pesanan contoh (`ID 1001–1005`) agar seluruh fitur dapat langsung diuji.
- **Menu berulang:** Program menggunakan perulangan `do-while` dengan percabangan `if - else if - else` untuk menampilkan 6 menu utama (`1–6`) dan opsi keluar (`0`) hingga pengguna memilih berhenti.
- **Pencatatan produk dan pesanan:** Pada `tambahProduk()`, satuan divalidasi dengan perulangan `while (1)` agar hanya menerima `pcs`, `lembar`, atau `meter`. Pada `tambahPesanan()`, harga diambil otomatis lewat `cariIndexProduk()`, total harga dihitung, `idPesanan` dibuat berurutan mulai dari `1001`, dan frekuensi `jumlahDipesan` pada produk terkait bertambah `1`.
- **Validasi input dan data kosong:** Pembacaan angka menggunakan `bacaAngka()` (`fgets()` + `sscanf()`) sehingga masukan berupa huruf atau baris kosong tidak menyebabkan *infinite loop*. Setiap menu juga mengecek `nProduk == 0` atau `nPesanan == 0` sebelum mengolah data.

## 5. Rancangan Data dan Pembagian Fungsi
**Struct dan array:** Program menggunakan dua entitas yang disimpan dalam array statis:
1. `struct Produk` (`produk[20]`): menyimpan `idProduk`, `namaProduk`, `satuanProduk`, `hargaProduk`, dan `jumlahDipesan` (berapa kali produk masuk ke catatan pesanan).
2. `struct Pesanan` (`pesanan[50]`): menyimpan `idPesanan`, `namaPelanggan`, `idProduk` (penghubung ke array `produk`), `jumlahPesanan`, `totalHargaPesanan`, dan `statusPesanan` (`0` = Menunggu dibuat, `1` = Siap diambil).

Pemisahan dua struct ini menjaga efisiensi memori agar nama, satuan, dan harga produk tidak perlu disimpan berulang kali di setiap catatan pesanan.

**Pembagian fungsi:**

| Fungsi | Tanggung jawab |
| :--- | :--- |
| `tambahProduk()` | Menambah produk baru dengan validasi kapasitas, nama kosong, satuan, dan harga `> 0` |
| `tambahPesanan()` | Mencatat pesanan baru, menghitung total harga otomatis, dan menambah `jumlahDipesan` produk |
| `tampilkanDataPesanan()` | Menampilkan seluruh tabel pesanan beserta rekapitulasi status dan total omzet |
| `ubahStatusPesanan()` | Mengubah status pesanan (`0` atau `1`) berdasarkan `idPesanan` |
| `sortingProdukTerlaris()` | Mengurutkan produk dari `jumlahDipesan` terbanyak ke tersedikit (*Insertion Sort*) |
| `searchingPesananPelanggan()` | Mencari pesanan berdasarkan sebagian nama pelanggan (*Sequential Search*) |
| `dataDummy()` | Memuat 5 data produk dan 5 data pesanan contoh saat program dimulai |
| `bacaAngka()` & `bacaTeks()` | Membaca dan memvalidasi input angka maupun teks berspasi dengan aman |
| `cariIndexProduk()` | Mencari posisi indeks produk di array berdasarkan `idProduk` |
| `keHurufKecil()` | Mengubah teks menjadi huruf kecil agar pencarian tidak peka huruf besar/kecil |
| `namaStatus()` | Mengonversi kode status (`0`/`1`) menjadi teks keterangan |
| `tampilkanDaftarPesanan()` | Mencetak satu baris detail pesanan untuk menu daftar maupun hasil pencarian |
| `main()` | Memuat data awal dan menjalankan perulangan menu utama |

## 6. Pemilihan Algoritma Sorting dan Searching
**Insertion Sort (berdasarkan `jumlahDipesan`, terbesar ke terkecil):**
- **Alasan pemilihan:** Kriteria pengurutan menggunakan frekuensi pemesanan (`jumlahDipesan`), bukan harga atau jumlah satuan, sehingga adil membandingkan produk dengan satuan berbeda (misalnya meter dengan lembar). *Insertion Sort* dipilih karena jumlah data produk relatif kecil (maksimal 20), cara kerjanya sederhana seperti menyusun kartu, dan bersifat stabil (*stable sort*) sehingga produk dengan jumlah pesanan sama tetap mempertahankan urutan ID awalnya.
- **Kelebihan dan kekurangan:** Sangat efisien untuk data berukuran kecil dan hampir terurut, namun memiliki kompleksitas waktu jika digunakan pada kumpulan data berskala besar. Karena posisi elemen array `produk` berubah setelah diurutkan, hubungan pesanan ke produk tetap aman menggunakan `cariIndexProduk(idProduk)`.

**Sequential Search (berdasarkan `namaPelanggan`, *case-insensitive*):**
- **Alasan pemilihan:** Data pesanan tersimpan berdasarkan urutan waktu masuk (`idPesanan`), bukan berdasarkan abjad nama pelanggan. *Sequential Search* dipilih karena dapat memeriksa data secara berurutan dari indeks `0` hingga `nPesanan - 1` tanpa harus mengurutkan data terlebih dahulu, serta mampu menampilkan seluruh pesanan milik pelanggan yang sama sekaligus (termasuk pencarian sebagian nama menggunakan `strstr()` setelah diubah ke huruf kecil dengan `keHurufKecil()`).
- **Perbandingan dengan Binary Search:** *Binary Search* tidak dipilih karena mensyaratkan data terurut berdasarkan kunci pencarian (nama pelanggan) dan hanya cocok untuk mencari satu kecocokan persis, sedangkan pengguna membutuhkan seluruh riwayat pesanan pelanggan dari berbagai status pengerjaan.

## 7. Hasil Pengujian
Pengujian dilakukan secara manual di terminal Windows 11 menggunakan compiler GCC terhadap **12 kasus uji**, dan seluruhnya berstatus **Berhasil**. Skenario yang diuji mencakup alur normal tambah produk dan pesanan, kondisi data kosong (dengan menonaktifkan `dataDummy()` sementara), pencarian nama ditemukan maupun tidak ditemukan, pengurutan peringkat terlaris, perubahan status pesanan dan rekap omzet, serta validasi input tidak valid (pilihan menu salah/huruf, satuan di luar ketentuan, harga `<= 0`, ID produk tidak ada, dan batas kapasitas penuh 20 produk serta 50 pesanan). Tidak ditemukan kasus yang gagal; tabel pengujian lengkap tercantum pada `pengujian.md`.

## 8. Kesimpulan dan Pengembangan
Program **Sistem Manajemen Pemesanan Produk Percetakan** berhasil membantu menyelesaikan permasalahan utama pencatatan manual di usaha percetakan, khususnya dalam otomatisasi perhitungan total harga pesanan, pemantauan status pengerjaan dan total omzet, serta percepatan pencarian pesanan pelanggan dan pemeringkatan produk terlaris.

Pengembangan lanjutan yang dapat dilakukan di masa mendatang meliputi penambahan fitur penyimpanan dan pembacaan data permanen ke berkas eksternal (`.txt` atau `.csv`), fitur ubah dan hapus data pesanan, serta dukungan pencatatan lebih dari satu jenis produk dalam satu catatan pesanan.

## Lampiran
- Rancangan sistem dan diagram alur: [rancangan.md](rancangan.md)
- Tabel lengkap hasil pengujian: [pengujian.md](pengujian.md)
- Catatan proses pengerjaan: [catatan-proses.md](catatan-proses.md)