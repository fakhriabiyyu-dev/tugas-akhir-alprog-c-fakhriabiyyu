#include <stdio.h>

tambahProduk() {

}

tambahPesanan() {

}

ubahStatusPesanan() {

}

sortingProdukTerlaris() {

}

searchingPesananPelanggan() {
    
}

int main() {
    int pilih;

    do {
        printf("-- Pilih Menu --");
        printf("1. Tambah Produk\n2. Tambah Pesanan\n3. Tampilkan Daftar Pesanan\n4. Ubah Status Pesanan\n5. Tampilkan Produk Terlaris\n6. Cari Data Pesanan Pelanggan\n0. Keluar");
        printf("---------------------------------");
        printf("Pilih Menu (Masukkan angka range 0-6): ");
        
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