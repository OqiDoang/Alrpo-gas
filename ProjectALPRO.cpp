#include <iostream>
#include <string>

using namespace std;

int main() {
    // --- SEKUAN: Inisialisasi Data ---
    string produk[] = {"Buku", "Pena", "Tas"};
    int harga[] = {50000, 5000, 150000};
    int pilihan, jumlah, metode, totalBelanja = 0;
    char lanjut;

    cout << "=== WELCOME TO ONLINE SHOP ===" << endl;

    // --- PERULANGAN: Memasukkan ke Keranjang ---
    do {
        cout << "\nDaftar Produk:" << endl;
        for(int i = 0; i < 3; i++) {
            cout << i+1 << ". " << produk[i] << " - Rp" << harga[i] << endl;
        }

        cout << "Pilih nomor produk (1-3): ";
        cin >> pilihan;

        // --- KONDISIONAL: Validasi Pilihan Produk ---
        if (pilihan >= 1 && pilihan <= 3) {
            cout << "Masukkan jumlah " << produk[pilihan-1] << ": ";
            cin >> jumlah;
            totalBelanja += harga[pilihan-1] * jumlah; // Sekuen hitung total
            cout << "Berhasil ditambah ke keranjang." << endl;
        } else {
            cout << "Pilihan tidak valid!" << endl;
        }

        cout << "Tambah barang lagi? (y/n): ";
        cin >> lanjut;

    } while (lanjut == 'y' || lanjut == 'Y');

    // --- KONDISIONAL & SEKUAN: Metode Pembayaran ---
    if (totalBelanja > 0) {
        cout << "\nTotal Belanja Anda: Rp" << totalBelanja << endl;
        cout << "Pilih Metode Pembayaran:" << endl;
        cout << "1. Transfer Bank" << endl;
        cout << "2. E-Wallet (Dana/OVO)" << endl;
        cout << "3. COD (Bayar di Tempat)" << endl;
        cout << "Pilihan (1-3): ";
        cin >> metode;

        cout << "\n--- STRUK PEMBAYARAN ---" << endl;
        cout << "Total Bayar: Rp" << totalBelanja << endl;
        
        if (metode == 1) cout << "Metode: Transfer Bank" << endl;
        else if (metode == 2) cout << "Metode: E-Wallet" << endl;
        else if (metode == 3) cout << "Metode: COD" << endl;
        else cout << "Metode: Tidak Teridentifikasi" << endl;

        cout << "Status: Menunggu Pembayaran" << endl;
    } else {
        cout << "Keranjang kosong." << endl;
    }

    return 0;
}