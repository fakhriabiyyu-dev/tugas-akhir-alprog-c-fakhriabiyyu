#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_PRODUK 20
#define MAX_PESANAN 50

// Bagian Mendeklarasikan Struct  
typedef struct {
    int idProduk;
    char namaProduk[30];
    char satuanProduk[15];
    int hargaProduk;
    int jumlahDipesan;
} Produk;

typedef struct {
    int idPesanan;
    char namaPelanggan[30];
    int idProduk;
    int jumlahPesanan;
    int totalHargaPesanan;
    int statusPesanan;
} Pesanan;

Produk produk[MAX_PRODUK];
Pesanan pesanan[MAX_PESANAN];
int nProduk = 0;
int nPesanan = 0;

// (Start Fungsi Tambahan)
int bacaAngka() {
    char s[25];
    int angka;
    if (fgets(s, sizeof s, stdin) == NULL) return -1;
    if (sscanf(s, "%d", &angka) != 1) return -1;
    return angka;
}

void bacaTeks(char *tujuan, int ukuran) {
    if (fgets(tujuan, ukuran, stdin) != NULL) // Kalau nilainya 1 atau berhasil dan bukan kosong, maka fungsinya berjalan 
    {
        tujuan[strcspn(tujuan, "\n")] = '\0';
    } else {
        tujuan[0] = '\0';
    }
}

int cariIndexProduk(int idYangDicari) {
    for(int i = 0; i < nProduk; i++) {
        if (produk[i].idProduk == idYangDicari) return i;
    }
    return -1;
}

void keHurufKecil(char *s) {
    for (int i = 0; s[i]; i++) {
        s[i] = tolower((unsigned char)s[i]);
    }
}

// Mengubah status pesanan
const char* namaStatus(int status) {
    if (status == 1) return "Siap diambil";
    return "Menunggu dibuat";
}

void tampilkanDaftarPesanan(int idx) {
    int idxProd = cariIndexProduk(pesanan[idx].idProduk);
    char namaProd[30] = "Tidak diketahui";
    char satuanProd[15] = "-";
    int hargaSatuan = 0;

    if (idxProd != -1) {
        strcpy(namaProd, produk[idxProd].namaProduk);
        strcpy(satuanProd, produk[idxProd].satuanProduk);
        hargaSatuan = produk[idxProd].hargaProduk;
    }

    char infoJumlah[25];
    sprintf(infoJumlah, "%d %s", pesanan[idx].jumlahPesanan, satuanProd);

    printf("%-5d %-15s %-16s %-12s Rp %-10d Rp %-11d %s\n",
           pesanan[idx].idPesanan,
           pesanan[idx].namaPelanggan,
           namaProd,
           infoJumlah,
           hargaSatuan,
           pesanan[idx].totalHargaPesanan,
           namaStatus(pesanan[idx].statusPesanan));
}
// (END FUNGSI TAMBAHAN)

// (START DATA DUMMY)
void dataDummy() {
    // 5 Data Produk Contoh
    Produk contohProd[5] = {
        {1, "Stiker Vinyl", "pcs", 5000, 2},
        {2, "Brosur A5", "lembar", 1500, 1},
        {3, "Spanduk Banner", "meter", 30000, 1},
        {4, "Kartu Nama", "pcs", 35000, 1},
        {5, "Undangan Lipat", "pcs", 4000, 0}
    };
    for (int i = 0; i < 5; i++) {
        produk[i] = contohProd[i];
    }
    nProduk = 5;

    // 5 Data Pesanan Contoh
    Pesanan contohPes[5] = {
        {1001, "Budi Santoso", 1, 10, 50000, 1},
        {1002, "Siti Aminah", 2, 100, 150000, 0},
        {1003, "Andi Wijaya", 3, 3, 90000, 0},
        {1004, "Budi Santoso", 4, 2, 70000, 1},
        {1005, "Rina Marlina", 1, 20, 100000, 0}
    };
    for (int i = 0; i < 5; i++) {
        pesanan[i] = contohPes[i];
    }
    nPesanan = 5;
}
// (END DATA DUMMY)


// (START FUNGSI UTAMA)

void tambahProduk() {
    if (nProduk >= MAX_PRODUK) {
        printf("\nKapasitas produk hanya mencapai 20 saja!\n");
        return;
    }

    printf("\n========== TAMBAH PRODUK ==========\n");
    printf("Nama Produk: ");
    bacaTeks(produk[nProduk].namaProduk, sizeof produk[nProduk].namaProduk);
    if(strlen(produk[nProduk].namaProduk) == 0) {
        printf("Nama produk tidak boleh kosong.\n");
        return;
    }

    while (1) {
        printf("Satuan (pcs/lembar/meter): ");
        bacaTeks(produk[nProduk].satuanProduk, sizeof produk[nProduk].satuanProduk);
        if (strcmp(produk[nProduk].satuanProduk, "pcs") == 0 ||
            strcmp(produk[nProduk].satuanProduk, "lembar") == 0 ||
            strcmp(produk[nProduk].satuanProduk, "meter") == 0) {
            break;
        }
        printf("Satuan tidak valid. Pilih salah satu: pcs, lembar, meter.\n");
    }

    printf("Harga satuan (Rp): ");
    produk[nProduk].hargaProduk = bacaAngka();
    if (produk[nProduk].hargaProduk <= 0) {
        printf("Harga produk harus lebih daripada 0 (dan berupa angka).\n");
        return;
    }

    produk[nProduk].idProduk = nProduk + 1;
    produk[nProduk].jumlahDipesan = 0;
    nProduk++;
    
    printf("\n[BERHASIL] Produk baru berhasil ditambahkan!\n");
    printf("----------------------------------------\n");
    printf("ID Produk    : %d\n", produk[nProduk - 1].idProduk);
    printf("Nama Produk  : %s\n", produk[nProduk - 1].namaProduk);
    printf("Satuan       : %s\n", produk[nProduk - 1].satuanProduk);
    printf("Harga Satuan : Rp %d\n", produk[nProduk - 1].hargaProduk);
    printf("----------------------------------------\n");
}

void tambahPesanan() {
    if (nProduk == 0) {
        printf("\nBelum ada produk yang dimasukkan. Tambahkan produk terlebih dahulu.\n");
        return;
    }

    if (nPesanan >= MAX_PESANAN) {
        printf("\nKapasitas pesanan sudah penuh! (maksimal 50 pesanan)\n");
        return;
    }

    printf("\n========================= DAFTAR PRODUK TERSEDIA =========================\n");
    printf("%-4s %-30s %-15s %s\n", "ID", "Nama Produk", "Satuan", "Harga Satuan");
    printf("------------------------------------------------------------------------\n");
    for (int i = 0; i < nProduk; i++) {
        printf("%-4d %-30s %-15s Rp %d\n", 
            produk[i].idProduk, 
            produk[i].namaProduk, 
            produk[i].satuanProduk, 
            produk[i].hargaProduk);
    }

    printf("\nMencatat pesanan apa? (Masukkan Id Produk): ");
    int idProduk = bacaAngka();
    int idxProduk = cariIndexProduk(idProduk);
    if (idxProduk == -1) {
        printf("ID produk tidak ditemukan.\n");
        return;
    }

    printf("Nama Pelanggan: ");
    bacaTeks(pesanan[nPesanan].namaPelanggan, sizeof pesanan[nPesanan].namaPelanggan);
    if (strlen(pesanan[nPesanan].namaPelanggan) == 0) {
        printf("Nama pelanggan tidak boleh kosong.\n");
        return;
    }

    printf("Jumlah Pesanan (%s): ", produk[idxProduk].satuanProduk);
    int jumlahYangInginDipesan = bacaAngka();
    if (jumlahYangInginDipesan <= 0) {
        printf("Jumlah pesanan harus lebih dari 0.\n");
        return;
    }

    int idBaru;
    if (nPesanan == 0) {
        idBaru = 1001;
    } else {
        idBaru = pesanan[nPesanan - 1].idPesanan + 1;
    }

    pesanan[nPesanan].idPesanan = idBaru;
    pesanan[nPesanan].idProduk = produk[idxProduk].idProduk;
    pesanan[nPesanan].jumlahPesanan = jumlahYangInginDipesan;  
    pesanan[nPesanan].totalHargaPesanan = jumlahYangInginDipesan * produk[idxProduk].hargaProduk;
    pesanan[nPesanan].statusPesanan = 0;

    produk[idxProduk].jumlahDipesan++;   // data untuk sorting terlaris
    nPesanan++;                          // pesanan resmi tersimpan

    printf("\n[BERHASIL] Pesanan baru berhasil dicatat!\n");
    printf("----------------------------------------\n");
    printf("ID Pesanan   : %d\n", pesanan[nPesanan - 1].idPesanan);
    printf("Pelanggan    : %s\n", pesanan[nPesanan - 1].namaPelanggan);
    printf("Produk       : %s (%d %s)\n", produk[idxProduk].namaProduk, jumlahYangInginDipesan, produk[idxProduk].satuanProduk);
    printf("Total Harga  : Rp %d\n", pesanan[nPesanan - 1].totalHargaPesanan);
    printf("Status       : %s\n", namaStatus(pesanan[nPesanan - 1].statusPesanan));
    printf("----------------------------------------\n");
}

void tampilkanDataPesanan() {
    if (nPesanan == 0) {
        printf("\nAnda belum memiliki pesanan apapun hari ini.\n");
        return;
    }

    int totalOmzet = 0;
    int jmlMenunggu = 0;
    int jmlSiap = 0;

    printf("\n=== DAFTAR PESANAN PERCETAKAN ===\n");
    printf("%-5s %-15s %-16s %-12s %-13s %-14s %s\n",
           "ID", "Pelanggan", "Produk", "Jumlah", "Harga Satuan", "Total Harga", "Status");
    printf("-----------------------------------------------------------------------------------------------\n");

    for (int i = 0; i < nPesanan; i++) {
        tampilkanDaftarPesanan(i);
        totalOmzet += pesanan[i].totalHargaPesanan;
        if (pesanan[i].statusPesanan == 0) {
            jmlMenunggu++;
        } else {
            jmlSiap++;
        }
    }

    printf("-----------------------------------------------------------------------------------------------\n");
    printf("=== REKAPITULASI PESANAN ===\n");
    printf("Total Pesanan   : %d pesanan\n", nPesanan);
    printf("Menunggu dibuat : %d pesanan\n", jmlMenunggu);
    printf("Siap diambil    : %d pesanan\n", jmlSiap);
    printf("Total Omzet     : Rp %d\n", totalOmzet);
}

void ubahStatusPesanan() {
    if (nPesanan == 0) {
        printf("\nAnda belum memiliki pesanan apapun hari ini.\n");
        return;
    }

    printf("\n=== UBAH STATUS PESANAN ===\n");
    printf("Masukkan ID Pesanan (contoh: 1001): ");
    int idCari = bacaAngka();

    int idx = -1;
    for (int i = 0; i < nPesanan; i++) {
        if (pesanan[i].idPesanan == idCari) {
            idx = i;
            break;
        }
    }

    if (idx == -1) {
        printf("Pesanan dengan ID %d tidak ditemukan.\n", idCari);
        return;
    }

    printf("Pesanan ditemukan: %s (Status saat ini: %s)\n",
           pesanan[idx].namaPelanggan, namaStatus(pesanan[idx].statusPesanan));
    printf("Pilih status baru (0 = Menunggu dibuat, 1 = Siap diambil): ");
    int statusBaru = bacaAngka();

    if (statusBaru != 0 && statusBaru != 1) {
        printf("Pilihan status tidak valid.\n");
        return;
    }

    pesanan[idx].statusPesanan = statusBaru;
    printf("\n[BERHASIL] Status pesanan ID %d (%s) berhasil diubah menjadi '%s'.\n",
           idCari, pesanan[idx].namaPelanggan, namaStatus(statusBaru));
}

void sortingProdukTerlaris() {
    if (nProduk == 0) {
        printf("\nBelum ada produk yang dimasukkan.\n");
        return;
    }

    // Algoritma Insertion Sort (dari jumlahDipesan terbesar ke terkecil)
    for (int i = 1; i < nProduk; i++) {
        Produk kunci = produk[i];
        int j = i - 1;
        while (j >= 0 && produk[j].jumlahDipesan < kunci.jumlahDipesan) {
            produk[j + 1] = produk[j];
            j--;
        }
        produk[j + 1] = kunci;
    }

    printf("\n=== PERINGKAT PRODUK TERLARIS ===\n");
    printf("%-4s %-5s %-20s %-12s %-15s %s\n",
           "No", "ID", "Nama Produk", "Satuan", "Harga Satuan", "Jumlah Dipesan");
    printf("-------------------------------------------------------------------------\n");
    for (int i = 0; i < nProduk; i++) {
        printf("%-4d %-5d %-20s %-12s Rp %-12d %d kali\n",
               i + 1,
               produk[i].idProduk,
               produk[i].namaProduk,
               produk[i].satuanProduk,
               produk[i].hargaProduk,
               produk[i].jumlahDipesan);
    }
    printf("-------------------------------------------------------------------------\n");
    printf("[INFO] Produk terlaris saat ini: %s (dipesan %d kali).\n",
           produk[0].namaProduk, produk[0].jumlahDipesan);
}

void searchingPesananPelanggan() {
    if (nPesanan == 0) {
        printf("\nAnda belum memiliki pesanan apapun hari ini.\n");
        return;
    }

    char kunci[30], salinanNama[30];
    printf("\n=== CARI PESANAN PELANGGAN ===\n");
    printf("Masukkan nama pelanggan yang ingin dicari: ");
    bacaTeks(kunci, sizeof kunci);

    if (strlen(kunci) == 0) {
        printf("Kata kunci pencarian tidak boleh kosong.\n");
        return;
    }
    keHurufKecil(kunci);

    int ditemukan = 0;
    printf("\nHasil pencarian untuk '%s':\n", kunci);
    printf("%-5s %-15s %-16s %-12s %-13s %-14s %s\n",
           "ID", "Pelanggan", "Produk", "Jumlah", "Harga Satuan", "Total Harga", "Status");
    printf("-----------------------------------------------------------------------------------------------\n");

    // Sequential Search: periksa satu per satu dari indeks 0 sampai akhir
    for (int i = 0; i < nPesanan; i++) {
        strcpy(salinanNama, pesanan[i].namaPelanggan);
        keHurufKecil(salinanNama);

        if (strstr(salinanNama, kunci) != NULL) {
            tampilkanDaftarPesanan(i);
            ditemukan++;
        }
    }

    printf("-----------------------------------------------------------------------------------------------\n");
    if (ditemukan == 0) {
        printf("[INFO] Pesanan dengan nama yang mendekati '%s' tidak ditemukan.\n", kunci);
    } else {
        printf("[BERHASIL] Ditemukan %d pesanan untuk kata kunci '%s'.\n", ditemukan, kunci);
    }
}
// (END FUNGSI UTAMA)

int main() {
    dataDummy();
    int pilih;

    printf("===================================================\n");
    printf("       SISTEM MANAJEMEN PESANAN PERCETAKAN         \n");
    printf(" [INFO] %d produk dan %d pesanan awal telah dimuat.\n", nProduk, nPesanan);
    printf("===================================================\n");

    do {
        printf("\n-- Pilih Menu --");
        printf("\n1. Tambah Produk\n2. Tambah Pesanan\n3. Tampilkan Daftar Pesanan\n4. Ubah Status Pesanan\n5. Tampilkan Produk Terlaris\n6. Cari Data Pesanan Pelanggan\n0. Keluar");
        printf("\n---------------------------------");
        printf("\nPilih Menu (Masukkan angka range 0-6): ");
        pilih = bacaAngka();

        if (pilih == 1) {
            tambahProduk();
        } else if (pilih == 2) {
            tambahPesanan();
        } else if (pilih == 3) {
            tampilkanDataPesanan();
        } else if (pilih == 4) {
            ubahStatusPesanan();
        } else if (pilih == 5) {
            sortingProdukTerlaris();
        } else if (pilih == 6) {
            searchingPesananPelanggan();
        } else if (pilih == 0) {
            printf("\nTerimakasih telah menggunakan program ini.\n");
        } else {
            printf("\nPilihan tidak valid. Silakan masukkan angka 0-6.\n");
        }
    } while (pilih != 0);

    return 0;
}