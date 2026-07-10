#include <iostream>
#include <string>

using namespace std;

// === 10: POINTER & 6: ARRAY SATU DIMENSI ===
// Menggunakan pointer untuk mengakses dan menampilkan daftar produk
void tampilkanProduk(string* prod, int* hrg, int ukuran) {
    cout << "\nDaftar Produk Tersedia (Urutan Asli):" << endl;
    for(int i = 0; i < ukuran; i++) {
        // Menggunakan dereference pointer dengan offset *(ptr + i)
        cout << i+1 << ". " << *(prod + i) << " - Rp" << *(hrg + i) << endl;
    }
}

// === 7: SORTING (Bubble Sort) ===
// Mengurutkan produk berdasarkan harga dari yang termurah
void urutkanProdukBerdasarkanHarga(string prod[], int hrg[], int ukuran) {
    // Salin data ke array lokal agar array asli tidak berubah
    string p_salin[3];
    int h_salin[3];
    for(int i = 0; i < ukuran; i++) {
        p_salin[i] = prod[i];
        h_salin[i] = hrg[i];
    }

    // Algoritma Bubble Sort
    for(int i = 0; i < ukuran - 1; i++) {
        for(int j = 0; j < ukuran - i - 1; j++) {
            if(h_salin[j] > h_salin[j+1]) {
                // Tukar harga
                int tempHrg = h_salin[j];
                h_salin[j] = h_salin[j+1];
                h_salin[j+1] = tempHrg;
                // Tukar nama produk agar tetap sesuai
                string tempProd = p_salin[j];
                p_salin[j] = p_salin[j+1];
                p_salin[j+1] = tempProd;
            }
        }
    }

    cout << "\nRekomendasi Produk (Harga Termurah ke Termahal):" << endl;
    for(int i = 0; i < ukuran; i++) {
        cout << "- " << p_salin[i] << " (Rp" << h_salin[i] << ")" << endl;
    }
}

// === 7: SEARCHING (Linear Search) ===
// Mencari produk berdasarkan nama yang diinput user
void cariProduk(string prod[], int hrg[], int ukuran, string kataKunci) {
    bool ditemukan = false;
    cout << "\nHasil Pencarian untuk '" << kataKunci << "':" << endl;
    for(int i = 0; i < ukuran; i++) {
        // Menggunakan fungsi bawaan string::find untuk pencarian parsial
        if(prod[i].find(kataKunci) != string::npos) {
            cout << "-> " << prod[i] << " ditemukan di nomor " << i+1 << " dengan harga Rp" << hrg[i] << endl;
            ditemukan = true;
        }
    }
    if(!ditemukan) {
        cout << "Maaf, produk tidak ditemukan." << endl;
    }
}

// === 5: REKURSI ===
// Menghitung total harga barang secara rekursif (kuantitas * harga) tanpa loop
int hitungSubtotalRekursif(int hargaSatuan, int jumlahBeli) {
    if (jumlahBeli == 0) return 0; // Base case
    return hargaSatuan + hitungSubtotalRekursif(hargaSatuan, jumlahBeli - 1); // Recursion case
}

// === 4: PERULANGAN (ITERATIF-REKURSIF) ===
// Menampilkan animasi teks struk belanja secara bertahap menggunakan hitung mundur rekursif
void animasiLoadingStruk(int hitung) {
    if(hitung == 0) {
        cout << "--- STRUK PEMBAYARAN ONLINE SHOP ---" << endl;
        return;
    }
    cout << ". ";
    animasiLoadingStruk(hitung - 1); // Iterasi visual melalui rekursi
}

int main() {
    // === 1: SEKUAN (Inisialisasi Data dasar) ===
    string produk[] = {"Buku UTBK", "Pena Gel", "Tas Laptop"};
    int harga[] = {50000, 5000, 150000};
    int ukuranArray = 3;

    int pilihan, jumlah, metode;
    int totalBelanja = 0;
    char lanjut;
    string cari;

    // === 8 & 9: ARRAY DUA DIMENSI & ARRAY 1-2 DIMENSI ===
    // Baris merepresentasikan indeks transaksi belanja ke-n
    // Kolom 0: Indeks Produk, Kolom 1: Jumlah Beli, Kolom 2: Subtotal
    int keranjangBelanja[10][3]; 
    int jumlahJenisBarang = 0; // Pencatat jumlah baris yang terisi di array 2D

    cout << "=== WELCOME TO ONLINE SHOP ===" << endl;

    // Fitur Tambahan: Pencarian dan Fitur Sorting sebelum belanja
    cout << "\nApakah Anda ingin mencari produk terlebih dahulu? (y/n): ";
    cin >> lanjut;
    if(lanjut == 'y' || lanjut == 'Y') {
        cout << "Masukkan nama produk yang dicari: ";
        cin.ignore();
        getline(cin, cari);
        cariProduk(produk, harga, ukuranArray, cari);
    }

    // Menampilkan fitur rekomendasi urutan harga (Sorting)
    urutkanProdukBerdasarkanHarga(produk, harga, ukuranArray);

    // === 3: PERULANGAN (Do-While Loop Belanja) ===
    do {
        tampilkanProduk(produk, harga, ukuranArray);

        cout << "Pilih nomor produk (1-3): ";
        cin >> pilihan;

        // === 2: KONDISIONAL (Validasi Menu) ===
        if (pilihan >= 1 && pilihan <= ukuranArray) {
            cout << "Masukkan jumlah " << produk[pilihan-1] << ": ";
            cin >> jumlah;

            // Memanfaatkan Fungsi Rekursi (Poin 5) untuk kalkulasi sekuen harga
            int subTotal = hitungSubtotalRekursif(harga[pilihan-1], jumlah);
            totalBelanja += subTotal;

            // Menyimpan data ke dalam Array 2 Dimensi (Poin 8 & 9)
            keranjangBelanja[jumlahJenisBarang][0] = pilihan - 1; // Indeks barang
            keranjangBelanja[jumlahJenisBarang][1] = jumlah;      // Kuantitas
            keranjangBelanja[jumlahJenisBarang][2] = subTotal;    // Subtotal harga
            jumlahJenisBarang++;

            cout << "Berhasil ditambah ke keranjang. Subtotal: Rp" << subTotal << endl;
        } else {
            cout << "Pilihan tidak valid!" << endl;
        }

        cout << "Tambah barang lagi? (y/n): ";
        cin >> lanjut;

    } while ((lanjut == 'y' || lanjut == 'Y') && jumlahJenisBarang < 10);

    // --- Pemrosesan Akhir & Metode Pembayaran ---
    if (totalBelanja > 0) {
        
        // === 2: KONDISIONAL BERBENTUK POTONGAN HARGA (Diskon) ===
        int diskon = 0;
        if(totalBelanja >= 200000) {
            diskon = 20000; // Diskon Rp20.000 jika belanja di atas 200rb
            cout << "\nSelamat! Anda mendapatkan promo diskon Rp20.000" << endl;
        }

        cout << "\nTotal Belanja Sebelum Diskon: Rp" << totalBelanja << endl;
        totalBelanja -= diskon;
        cout << "Total Yang Harus Dibayar: Rp" << totalBelanja << endl;

        cout << "\nPilih Metode Pembayaran:" << endl;
        cout << "1. Transfer Bank" << endl;
        cout << "2. E-Wallet (Dana/OVO)" << endl;
        cout << "3. COD (Bayar di Tempat)" << endl;
        cout << "Pilihan (1-3): ";
        cin >> metode;

        // Memanggil Perulangan Iteratif-Rekursif untuk pemanis visual
        cout << "\nMemproses nota ";
        animasiLoadingStruk(5);

        // Membaca isi Array 2 Dimensi untuk rincian belanja di nota
        cout << "Daftar belanjaan Anda:" << endl;
        for(int i = 0; i < jumlahJenisBarang; i++) {
            int indeksBarang = keranjangBelanja[i][0];
            int qty = keranjangBelanja[i][1];
            int sub = keranjangBelanja[i][2];
            
            // Relasi Array 2D (keranjang) dengan Array 1D (produk)
            cout << "- " << produk[indeksBarang] << " x" << qty << " = Rp" << sub << endl;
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
    } else {
        cout << "Keranjang kosong. Terima kasih telah berkunjung!" << endl;
    }

    return 0;
}
