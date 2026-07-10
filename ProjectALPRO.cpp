#include <iostream>
#include <string>

using namespace std;

// =========================================================================
// CLASS 1: ENTITAS PRODUK (Membungkus data 1 dimensi menjadi objek nyata)
// =========================================================================
class Produk {
private:
    string nama;
    int harga;

public:
    // Constructor untuk inisialisasi produk
    Produk() : nama(""), harga(0) {}
    Produk(string namaProd, int hargaProd) : nama(namaProd), harga(hargaProd) {}

    // Getter untuk mengakses data private
    string getNama() const { return nama; }
    int getHarga() const { return harga; }

    // Setter untuk mengubah data jika diperlukan
    void setData(string namaProd, int hargaProd) {
        nama = namaProd;
        harga = hargaProd;
    }
};

// =========================================================================
// CLASS 2: MANAJER TOKO (Mengelola logika bisnis, sorting, dan keranjang)
// =========================================================================
class ManajerToko {
private:
    // === 6: ARRAY SATU DIMENSI (Berbasis Objek) ===
    Produk katalog[3];
    int ukuranKatalog;

    // === 8 & 9: ARRAY DUA DIMENSI (Database transaksi internal) ===
    // Baris: Transaksi ke-n | Kolom 0: Indeks Produk, Kolom 1: Qty, Kolom 2: Subtotal
    int keranjangBelanja[10][3];
    int jumlahJenisBarang;
    int totalBelanja;

    // === 5: REKURSI ===
    int hitungSubtotalRekursif(int hargaSatuan, int jumlahBeli) {
        if (jumlahBeli == 0) return 0; // Base case
        return hargaSatuan + hitungSubtotalRekursif(hargaSatuan, jumlahBeli - 1); // Recursion case
    }

    // === 4: PERULANGAN (ITERATIF-REKURSIF) ===
    void animasiLoadingStruk(int hitung) {
        if(hitung == 0) {
            cout << "--- STRUK PEMBAYARAN ONLINE SHOP ---" << endl;
            return;
        }
        cout << ". ";
        animasiLoadingStruk(hitung - 1);
    }

public:
    // Constructor Toko
    ManajerToko() {
        ukuranKatalog = 3;
        katalog[0] = Produk("Buku UTBK", 50000);
        katalog[1] = Produk("Pena Gel", 5000);
        katalog[2] = Produk("Tas Laptop", 150000);
        
        jumlahJenisBarang = 0;
        totalBelanja = 0;
    }

    // === 10: POINTER & Pointer Arithmetic ===
    void tampilkanProduk() {
        cout << "\nDaftar Produk Tersedia (Urutan Asli):" << endl;
        // Menggunakan pointer ke objek Produk
        Produk* ptrKatalog = katalog; 
        for(int i = 0; i < ukuranKatalog; i++) {
            // Mengakses objek lewat dereference pointer dengan offset *(ptr + i)
            cout << i+1 << ". " << (*(ptrKatalog + i)).getNama() 
                 << " - Rp" << (*(ptrKatalog + i)).getHarga() << endl;
        }
    }

    // === 7: SEARCHING (Linear Search) ===
    void cariProduk(string kataKunci) {
        bool ditemukan = false;
        cout << "\nHasil Pencarian untuk '" << kataKunci << "':" << endl;
        for(int i = 0; i < ukuranKatalog; i++) {
            if(katalog[i].getNama().find(kataKunci) != string::npos) {
                cout << "-> " << katalog[i].getNama() << " ditemukan di nomor " << i+1 
                     << " dengan harga Rp" << katalog[i].getHarga() << endl;
                ditemukan = true;
            }
        }
        if(!ditemukan) {
            cout << "Maaf, produk tidak ditemukan." << endl;
        }
    }

    // === 7: SORTING (Bubble Sort) ===
    void urutkanProdukBerdasarkanHarga() {
        // Salin data objek ke array lokal agar katalog asli aman
        Produk k_salin[3];
        for(int i = 0; i < ukuranKatalog; i++) {
            k_salin[i] = katalog[i];
        }

        // Bubble Sort untuk objek berdasarkan harga
        for(int i = 0; i < ukuranKatalog - 1; i++) {
            for(int j = 0; j < ukuranKatalog - i - 1; j++) {
                if(k_salin[j].getHarga() > k_salin[j+1].getHarga()) {
                    // Tukar posisi seluruh objek produk secara utuh
                    Produk temp = k_salin[j];
                    k_salin[j] = k_salin[j+1];
                    k_salin[j+1] = temp;
                }
            }
        }

        cout << "\nRekomendasi Produk (Harga Termurah ke Termahal):" << endl;
        for(int i = 0; i < ukuranKatalog; i++) {
            cout << "- " << k_salin[i].getNama() << " (Rp" << k_salin[i].getHarga() << ")" << endl;
        }
    }

    // Logika Transaksi Belanja
    void prosesBelanja() {
        char lanjut;
        int pilihan, jumlah;

        // === 3: PERULANGAN (Do-While Loop) ===
        do {
            tampilkanProduk();
            cout << "Pilih nomor produk (1-3): ";
            cin >> pilihan;

            // === 2: KONDISIONAL (Validasi) ===
            if (pilihan >= 1 && pilihan <= ukuranKatalog) {
                cout << "Masukkan jumlah " << katalog[pilihan-1].getNama() << ": ";
                cin >> jumlah;

                int subTotal = hitungSubtotalRekursif(katalog[pilihan-1].getHarga(), jumlah);
                totalBelanja += subTotal;

                // Menyimpan ke Array 2D
                keranjangBelanja[jumlahJenisBarang][0] = pilihan - 1; 
                keranjangBelanja[jumlahJenisBarang][1] = jumlah;      
                keranjangBelanja[jumlahJenisBarang][2] = subTotal;    
                jumlahJenisBarang++;

                cout << "Berhasil ditambah ke keranjang. Subtotal: Rp" << subTotal << endl;
            } else {
                cout << "Pilihan tidak valid!" << endl;
            }

            cout << "Tambah barang lagi? (y/n): ";
            cin >> lanjut;

        } while ((lanjut == 'y' || lanjut == 'Y') && jumlahJenisBarang < 10);
    }

    // Finalisasi Pembayaran & Cetak Nota
    void checkout() {
        if (totalBelanja == 0) {
            cout << "Keranjang kosong. Terima kasih telah berkunjung!" << endl;
            return;
        }

        // === 2: KONDISIONAL (Diskon) ===
        int diskon = 0;
        if(totalBelanja >= 200000) {
            diskon = 20000;
            cout << "\nSelamat! Anda mendapatkan promo diskon Rp20.000" << endl;
        }

        cout << "\nTotal Belanja Sebelum Diskon: Rp" << totalBelanja << endl;
        totalBelanja -= diskon;
        cout << "Total Yang Harus Dibayar: Rp" << totalBelanja << endl;

        int metode;
        cout << "\nPilih Metode Pembayaran:" << endl;
        cout << "1. Transfer Bank\n2. E-Wallet\n3. COD\nPilihan (1-3): ";
        cin >> metode;

        cout << "\nMemproses nota ";
        animasiLoadingStruk(5);

        // === 9: RELASI ARRAY 1-2 DIMENSI ===
        cout << "Daftar belanjaan Anda:" << endl;
        for(int i = 0; i < jumlahJenisBarang; i++) {
            int indeksBarang = keranjangBelanja[i][0];
            int qty = keranjangBelanja[i][1];
            int sub = keranjangBelanja[i][2];
            
            // Relasi antara ID di Array 2D dengan Nama di objek Katalog (Array 1D)
            cout << "- " << katalog[indeksBarang].getNama() << " x" << qty << " = Rp" << sub << endl;
        }
        cout << "------------------------------------" << endl;
        cout << "Diskon Potongan : Rp" << diskon << endl;
        cout << "Total Akhir     : Rp" << totalBelanja << endl;
        
        if (metode == 1) cout << "Metode          : Transfer Bank" << endl;
        else if (metode == 2) cout << "Metode          : E-Wallet" << endl;
        else if (metode == 3) cout << "Metode          : COD" << endl;
        else cout << "Metode          : Tidak Teridentifikasi" << endl;

        cout << "Status          : Menunggu Pembayaran" << endl;
        cout << "====================================" << endl;
    }
};

// =========================================================================
// MAIN FUNCTION (Fungsi Driver utama menjadi sangat bersih)
// =========================================================================
int main() {
    // === 1: SEKUAN (Instansiasi Objek Toko) ===
    ManajerToko toko;
    char lanjut;
    string cari;

    cout << "=== WELCOME TO ONLINE SHOP (OBJECT ORIENTED) ===" << endl;

    cout << "\nApakah Anda ingin mencari produk terlebih dahulu? (y/n): ";
    cin >> lanjut;
    if(lanjut == 'y' || lanjut == 'Y') {
        cout << "Masukkan nama produk yang dicari: ";
        cin.ignore();
        getline(cin, cari);
        toko.cariProduk(cari);
    }

    toko.urutkanProdukBerdasarkanHarga();
    toko.prosesBelanja();
    toko.checkout();

    return 0;
}
