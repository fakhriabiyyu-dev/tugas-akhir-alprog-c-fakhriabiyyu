#include <stdio.h>
#include <string.h>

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
// (END FUNGSI TAMBAHAN)


// Fungsi Utama 
void tambahProduk() {
    if (nProduk >= MAX_PRODUK) {
        printf("\nKapasitas produk hanya mencapai 20 saja!");
        return;
    }

    printf("========== TAMBAH PRODUK ==========\n");
    printf("Nama Produk: ");
    bacaTeks(produk[nProduk].namaProduk, sizeof produk[nProduk].namaProduk);
    if(strlen(produk[nProduk].namaProduk) == 0) {
        printf("Nama produk tidak boleh kosong\n");
        return;
    }

    printf("Satuan (pcs/lembar/meter): ");
    bacaTeks(produk[nProduk].satuanProduk, sizeof produk[nProduk].satuanProduk);
    if(strlen(produk[nProduk].satuanProduk) == 0) {
        printf("Satuan produk tidak boleh kosong\n");
        return;
    }

    printf("Harga satuan (Rp):");
    produk[nProduk].hargaProduk = bacaAngka();
    if (produk[nProduk].hargaProduk <= 0) {
        printf("Harga produk harus lebih daripada 0 (dan berupa angka)\n");
        return;
    }

    produk[nProduk].idProduk = nProduk + 1;
    produk[nProduk].jumlahDipesan = 0;
    nProduk++;
    
    printf("Produk '%s' berhasil ditambahkan dengan ID %d.\n", produk[nProduk - 1].namaProduk, produk[nProduk - 1].idProduk);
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

    printf("\n===== DAFTAR PRODUK TERSEDIA =====\n");
    printf("ID   Nama Produk        Satuan      Harga Satuan\n");
    printf("--------------------------------------------------\n");
    for (int i = 0; i < nProduk; i++) {
        printf("%-4d %-30s %-15s Rp.%d\n", produk[i].idProduk, produk[i].namaProduk, produk[i].satuanProduk, produk[i].hargaProduk);
    }

    printf("\n Mencatat pesanan apa? (Masukkan Id Produk): ");
    int idProduk = bacaAngka();
    int idxProduk = cariIndexProduk(idProduk);
    if (idxProduk == -1) {
        printf("ID produk tidak ditemukan.\n");
        return;
    }

    printf("Nama Pelanggan: ");
    bacaTeks(pesanan[nPesanan].namaPelanggan, sizeof pesanan[nPesanan].namaPelanggan);
    if (strlen(pesanan[nPesanan].namaPelanggan) == 0) {
        printf("Nama pelanggan tidak boleh kosong\n");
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
    // lalu printf pesan berhasil
}

void tampilkanDataPesanan() {

}

void ubahStatusPesanan() {

}

void sortingProdukTerlaris() {

}

void searchingPesananPelanggan() {
    
}

int main() {
    int pilih;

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