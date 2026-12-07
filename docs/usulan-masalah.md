# Usulan Masalah

**Nama / Kelas:** Muhammad Fakhri Abiyyu Earlyansyah / MKB-1A

**Judul Usulan:** Sistem Manajemen Pemesanan Produk Percetakan 

## 1. Masalah dan Pengguna

Yang akan menggunakan program ini adalah Pemilik Usaha Percetakan.
Masalah yang saya ambil adalah pemilik usaha percetakan sering mengelola pesanan produk percetakan mereka secara manual. Pemilik mencatat pesanan di buku tanpa urutan, sehingga untuk mengecek harga produk atau status pesanan seorang pelanggan, pemilik harus membuka halaman satu per satu. Akibatnya, proses pencarian memakan banyak waktu.

## 2. Bukti Konteks (Empathize)

Saya memilih topik ini karena saya pernah bekerja di usaha percetakan tersebut. Berdasarkan pengalaman saya, pencatatan pesanan di percetakan tersebut masih dilakukan secara manual atau ditulis tangan. Ketika kondisi pesanan sedang ramai, kertas catatan rentan hilang di antara tumpukan barang, dan pemilik sering kesulitan mengingat harga setiap produk yang dijual. Hal tersebut terjadi karena pemilik wirausaha mencatat detail pesanan pada lembaran kertas dan menyimpannya di atas meja kerja.

## 3. Solusi dan Manfaat

Program ini diharapkan dapat memberikan solusi yang dibutuhkan oleh calon pengguna. Program ini dapat mencatat produk yang akan dijual, mencatat setiap pesanan pembeli, menampilkan daftar pesanan beserta status proses (Menunggu dibuat / Siap diambil), menghitung jumlah pesanan per status dan total omzet, mengubah status pesanan, mengurutkan peringkat produk terlaris, serta mencari data pesanan berdasarkan nama pelanggan.

Manfaat dibuatnya program ini: 
- Data pemesanan produk percetakan tersimpan dan tercatat rapi di dalam program.
- Pemilik wirausaha tidak perlu menghafal harga setiap produk yang akan dijual.

## 4. Batasan

- Program ini masih berjalan di terminal, belum memiliki tampilan Graphical User Interface (GUI) dan koneksi basis data permanen.
- Program tidak memiliki fitur pembayaran langsung dan cetak struk nota.
- Di dalam program tidak ada atribut yang mencatat stok pasti bahan setiap produk (berdasarkan hasil pengamatan di lapangan, setiap produk memiliki satuan yang berbeda-beda, dan stok bahan tidak dihitung secara pasti, melainkan hanya diperkirakan ketersediaannya secara manual oleh pemilik).

## 5. Rencana Data

**Struct Produk**

| Atribut | Tipe Data | Keterangan |
| :--- | :--- | :--- |
| idProduk | int | Nomor produk (1, 2, 3, ...), dibuat otomatis |
| namaProduk | char[30] | Nama produk |
| satuanProduk | char[15] | Satuan jual (pcs, lembar, meter) |
| hargaProduk | int | Harga per satuan |
| jumlahDipesan | int | Berapa kali produk dipesan (kunci pengurutan) |

**Struct Pesanan**

| Atribut | Tipe Data | Keterangan |    
| :--- | :--- | :--- |
| idPesanan | int | Nomor pesanan (1001, 1002, ...), dibuat otomatis |
| namaPelanggan | char[30] | Nama pelanggan |
| idProduk | int | Penghubung ke produk yang dipesan |
| jumlahPesanan | int | Jumlah pesanan sesuai satuan produk |
| totalHargaPesanan | int | jumlahPesanan x hargaProduk, dihitung otomatis oleh program |
| statusPesanan | int | 0 = Menunggu dibuat, 1 = Siap diambil |

- Kapasitas array: 20 data produk dan 50 data pesanan.

## 6. Rencana Sorting dan Searching

| Jenis | Kriteria | Algoritma | Alasan |
| :--- | :--- | :--- | :--- |
| Sorting | Jumlah dipesan, dari terbanyak ke tersedikit, pada array produk | Insertion Sort | Yang dihitung adalah frekuensi pemesanan, bukan harga atau jumlah satuan, sehingga adil untuk produk dengan harga dan satuan berbeda. Hasilnya menunjukkan produk terlaris. Jumlah data kecil dan algoritmanya mudah dijelaskan. |
| Searching | Nama pelanggan (boleh sebagian nama, tidak membedakan huruf besar dan kecil), pada array pesanan | Sequential Search | Nama pelanggan tidak terurut, sedangkan Binary Search mengharuskan data diurutkan terlebih dahulu berdasarkan nama. Sequential Search menampilkan semua pesanan atas nama tersebut dari semua status. |