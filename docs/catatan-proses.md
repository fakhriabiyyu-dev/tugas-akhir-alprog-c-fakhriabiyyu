# Catatan Proses Pengerjaan

## 1. Tahap Analisis Masalah, Rancangan Awal & Fitur Dasar
- **Tanggal / Tahap:** Sabtu, 5 Desember 2026 — Tahap Usulan Masalah, Rancangan Flowchart & Implementasi Dasar
- **Pekerjaan yang dilakukan:** Melakukan analisis masalah pencatatan pesanan manual di usaha percetakan, menyusun draf awal `usulan-masalah.md`, mulai merancang *flowchart* alur program, mendefinisikan struktur data *array of struct* (`Produk` dan `Pesanan`), serta mengimplementasikan fungsi dasar `tambahProduk()` dan `tambahPesanan()`.
- **Kendala atau keputusan:** Meluangkan waktu untuk mempelajari cara kerja `struct` dan bagaimana menghubungkan data antara `struct Produk` dan `struct Pesanan` tanpa tertukar indeksnya saat menghitung total harga pesanan.
- **Perubahan yang dibuat:** Menetapkan `idProduk` sebagai penghubung di `struct Pesanan` serta menambahkan fungsi pembantu `cariIndexProduk()` untuk melacak posisi indeks produk di dalam array secara aman.

## 2. Tahap Pengembangan Validasi Input & Tampilan Rekapitulasi
- **Tanggal / Tahap:** Minggu, 6 Desember 2026 — Tahap Penyusunan Rancangan & Pengembangan Fitur Tampilan
- **Pekerjaan yang dilakukan:** Menyusun draf dokumentasi `rancangan.md`, merevisi validasi input satuan produk pada fungsi `tambahProduk()`, merapikan format kolom tabel daftar produk di `tambahPesanan()`, serta menambahkan fungsi `tampilkanDataPesanan()` untuk menampilkan daftar pesanan beserta rekapitulasi status dan total omzet.
- **Kendala atau keputusan:** Pada awalnya, satuan produk belum dibatasi sehingga input satuan yang tidak sesuai langsung membatalkan proses dan kembali ke menu utama. Selain itu, diperlukan penyesuaian format cetak agar tampilan tabel daftar produk di terminal rapi dan mudah dibaca.
- **Perubahan yang dibuat:** Mengubah pengecekan satuan pada `tambahProduk()` dari percabangan `if` menjadi perulangan `while (1)` agar program terus meminta input ulang hingga pengguna memasukkan satuan yang valid (`pcs`, `lembar`, atau `meter`), serta merapikan spasi kolom tabel pada `tambahPesanan()`.

## 3. Tahap Penyelesaian Fitur Inti, Perbaikan Pesan & Sinkronisasi Repositori
- **Tanggal / Tahap:** Senin, 7 Desember 2026 — Tahap Implementasi Lanjutan, Bug Fixing & Unggah Dokumentasi
- **Pekerjaan yang dilakukan:** Menambahkan sisa fungsi utama yaitu `ubahStatusPesanan()`, `sortingProdukTerlaris()`, dan `searchingPesananPelanggan()`, memperbaiki beberapa *bug* tampilan pesan, melakukan pengujian awal terhadap fungsi-fungsi yang baru ditambahkan, serta mengunggah `usulan-masalah.md`, `rancangan.md`, dan gambar *flowchart* (`flowchart.drawio.png`) ke repositori GitHub.
- **Kendala atau keputusan:** Mempelajari cara kerja algoritma pengurutan (*Insertion Sort*) dan pencarian (*Sequential Search*), menemukan beberapa fungsi yang belum menampilkan pesan konfirmasi keberhasilan setelah pengguna selesai menginput data, serta menyesuaikan isi dokumen agar selaras dengan kode program. Selain itu, tautan gambar *flowchart* di `rancangan.md` sempat tidak muncul di GitHub karena perbedaan nama berkas.
- **Perubahan yang dibuat:** Melengkapi pesan umpan balik (`printf`) konfirmasi keberhasilan dan ringkasan hasil pada fungsi-fungsi utama, menyelaraskan isi `usulan-masalah.md` dan `rancangan.md` (termasuk menambahkan fungsi `dataDummy()` ke daftar fungsi), serta memperbaiki pemanggilan gambar menjadi `flowchart.drawio.png`.

## 4. Tahap Pengujian Menyeluruh & Finalisasi Dokumentasi
- **Tanggal / Tahap:** Selasa, 8 Desember 2026 — Tahap Pengujian Manual & Penyusunan Dokumen Akhir
- **Pekerjaan yang dilakukan:** Melengkapi dan menjalankan seluruh 12 kasus uji secara manual di terminal untuk menyusun `docs/pengujian.md`, menyusun `docs/catatan-proses.md` berdasarkan riwayat pengerjaan dari hari Sabtu hingga Selasa, serta mempersiapkan berkas dokumentasi akhir lainnya (`laporan.md`, `penggunaan-ai.md`, dan `README.md`).
- **Kendala atau keputusan:** Proses pengujian membutuhkan ketelitian dan waktu untuk mencoba setiap skenario satu per satu secara manual—mulai dari alur normal, kondisi data kosong, pencarian, pengurutan, validasi input salah, hingga batas kapasitas maksimum array.
- **Perubahan yang dibuat:** Menjalankan pengujian bertahap (termasuk menonaktifkan pemanggilan `dataDummy()` sementara untuk menguji kondisi data kosong), mendokumentasikan seluruh hasil aktual ke dalam `docs/pengujian.md`, dan merapikan catatan proses pengerjaan ke format Markdown.