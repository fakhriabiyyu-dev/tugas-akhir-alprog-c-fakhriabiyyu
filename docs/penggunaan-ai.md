# Pernyataan Penggunaan AI dan Sumber Lain

## 1. Pernyataan Penggunaan AI

Saya menggunakan AI dalam tugas ini. Bantuan yang saya peroleh berupa diskusi alur program, penjelasan konsep dan fungsi bahasa C, pengecekan potensi *bug* serta saran perapihan kode, dan saran struktur penyusunan dokumen.

Penggunaan AI hanya dimanfaatkan sebagai referensi pendukung dan tidak menggantikan pemahaman maupun pengambilan keputusan secara mandiri. Kontribusi utama dalam pengerjaan tugas akhir ini dilakukan secara mandiri, mulai dari menganalisis masalah nyata di usaha percetakan, merancang struktur data Produk dan Pesanan, menulis draf utama fungsi-fungsi program, serta melakukan kompilasi dan pengujian manual secara menyeluruh; dan cara saya memeriksa hasilnya adalah dengan mengompilasi ulang program menggunakan GCC, menguji seluruh fitur serta kasus uji di terminal, dan membaca ulang seluruh dokumen agar sesuai dengan perilaku aktual program. Seluruh keluaran AI diperiksa kembali dan disesuaikan dengan kebutuhan proyek yang sebenarnya.

## 2. Sumber Pustaka dan Referensi Belajar Lain

- Modul dan materi perkuliahan Algoritma dan Pemrograman C (dasar pemrograman, fungsi, *array of struct*, *sorting*, dan *searching*)
- Referensi pustaka standar bahasa C (`stdio.h`, `string.h`, `ctype.h`): https://www.tutorialspoint.com/c_standard_library/index.htm
- Konsep `EOF` pada bahasa C: https://www.tutorialspoint.com/article/eof-getc-and-feof-in-c
- Penggunaan fungsi pembacaan input `fgets()` pada bahasa C: https://aticleworld.com/fgets-in-c/
- Tutorial dasar input/output, fungsi, `enum`, dan operasi file pada bahasa C (Petani Kode):
  - https://www.petanikode.com/c-input-output/
  - https://www.petanikode.com/c-fungsi/
  - https://www.petanikode.com/c-enum/
  - https://www.petanikode.com/c-file/
- Video panduan pembuatan *flowchart*: https://youtu.be/u1huXRBkSbE?si=F3HFPNjKumPdM00B
- Video panduan menghubungkan Git ke GitHub: https://youtu.be/e-6OkXRqWaE?si=MNoTBm3IGa0vf0a-

## 3. Interaksi Paling Berpengaruh dengan AI

### Konsultasi Konsep, Alur Program, dan Fungsi Bahasa C
- **Prompt / pertanyaan:** Meminta penjelasan mengenai gambaran besar alur program manajemen pesanan percetakan serta cara kerja fungsi-fungsi di bahasa C yang dibutuhkan (seperti relasi antar-`struct`, *Insertion Sort*, dan *Sequential Search*).
- **Ringkasan keluaran:** AI memberikan penjelasan dasar, gambaran alur logika program, serta perbandingan pendekatan algoritma sebagai bahan pemahaman tambahan.
- **Bagian yang diterima / diubah / ditolak:** Penjelasan konsep dan alur dasar diterima lalu diterapkan ke dalam rancangan serta kode program; saran yang terlalu kompleks atau di luar batasan tugas akhir tidak digunakan.
- **Cara memeriksa hasilnya:** Membandingkan penjelasan dengan materi kuliah dan menguji alurnya secara langsung pada program C.

### Konsultasi Kendala Teknis dan Pengecekan Kode
- **Prompt / pertanyaan:** Meminta masukan terkait potensi *bug*, kelengkapan pesan konfirmasi setelah input data, serta kesesuaian antara kode di `src/main.c` dengan rancangan awal.
- **Ringkasan keluaran:** AI menunjukkan bagian yang berpotensi menimbulkan ketidaksesuaian dan memberikan saran penambahan pesan umpan balik (`printf`) agar interaksi di terminal lebih jelas.
- **Bagian yang diterima / diubah / ditolak:** Saran penambahan pesan konfirmasi diterima dan disesuaikan dengan kode asli, sedangkan saran perubahan struktur fungsi yang tidak diperlukan ditolak agar tetap mempertahankan program asli.
- **Cara memeriksa hasilnya:** Mengompilasi ulang `src/main.c` dengan perintah `gcc src/main.c -o program` dan menjalankan 12 skenario uji di terminal untuk memastikan tidak ada *error* maupun *bug*.

### Penyusunan Struktur dan Alur Dokumen Markdown
- **Prompt / pertanyaan:** Meminta arahan mengenai langkah-langkah pengisian serta struktur penulisan dokumen akhir (`rancangan.md`, `usulan-masalah.md`, `pengujian.md`, `catatan-proses.md`, `laporan.md`, dan `penggunaan-ai.md`) agar rapi dan konsisten.
- **Ringkasan keluaran:** AI memberikan kerangka susunan bab, saran perapihan tata bahasa, serta keselarasan istilah antara kode dan laporan.
- **Bagian yang diterima / diubah / ditolak:** Struktur kerangka dokumen diterima dan diisi berdasarkan fakta pengerjaan serta hasil pengujian mandiri; bagian yang terkesan berulang atau tidak sesuai kronologi pengerjaan diubah.
- **Cara memeriksa hasilnya:** Membaca ulang seluruh berkas Markdown di repositori dan mencocokkannya dengan ketentuan tugas akhir serta isi `src/main.c`.