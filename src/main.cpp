/* file : main.cpp  Program utama dan menu integrasi Sistem Manajemen Laundry Kiloan. Pembuat: Serlin */

#include <iostream>
#include <iomanip>
#include <limits>
#include <string>

#include "laundry.h"
#include "pesanan.h"
#include "antrian.h"
#include "undo.h"
#include "statistik.h"

using namespace std;

const int MENU_MIN = 0;
const int MENU_UTAMA_MAX = 4;
const int MENU_PESANAN_MAX = 6;
const int MENU_ANTRIAN_MAX = 3;

// Membersihkan sisa buffer input setelah pembacaan angka atau saat input gagal.
void bersihkanInput() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

// Membaca bilangan bulat dari user dalam rentang minNilai sampai maxNilai.
int bacaAngkaRentang(const string &prompt, int minNilai, int maxNilai) {
    int nilai = 0;
    while (true) {
        cout << prompt;
        if (cin >> nilai && nilai >= minNilai && nilai <= maxNilai) {
            bersihkanInput();
            return nilai;
        }
        cout << "Input tidak valid. Masukkan angka " << minNilai << " sampai " << maxNilai << "." << endl;
        bersihkanInput();
    }
}

// Membaca berat cucian dalam kg yang harus bernilai lebih dari nol.
float bacaBeratValid() {
    float berat = 0.0f;
    while (true) {
        cout << "Berat cucian (kg) : ";
        if (cin >> berat && berat > 0.0f) {
            bersihkanInput();
            return berat;
        }
        cout << "Berat harus berupa angka lebih dari 0." << endl;
        bersihkanInput();
    }
}

// Membaca teks satu baris yang tidak boleh kosong.
string bacaTeksWajib(const string &prompt) {
    string teks;
    while (true) {
        cout << prompt;
        getline(cin, teks);
        if (!teks.empty()) {
            return teks;
        }
        cout << "Input tidak boleh kosong." << endl;
    }
}

// I.S. sembarang.
// F.S. hasil terisi data pesanan valid dengan status awal Menunggu.
void bacaInputPesanan(Pesanan &hasil) {
    cout << "ID Pesanan        : ";
    while (!(cin >> hasil.id) || hasil.id <= 0) {
        cout << "ID harus berupa bilangan bulat positif. Coba lagi: ";
        bersihkanInput();
    }
    bersihkanInput();
    hasil.nama = bacaTeksWajib("Nama pelanggan    : ");
    hasil.berat = bacaBeratValid();
    tampilDaftarPaket(DAFTAR_PAKET, JUMLAH_PAKET);
    int pilihanPaket = bacaAngkaRentang("Pilih paket (1-3) : ", 1, JUMLAH_PAKET);
    hasil.paket = pilihanPaket - 1;
    hasil.status = STATUS_MENUNGGU;
}

// Menampilkan ringkasan satu data pesanan beserta total biayanya.
void tampilRingkasPesanan(const Pesanan &p) {
    cout << fixed << setprecision(2);
    cout << "ID     : " << p.id << endl;
    cout << "Nama   : " << p.nama << endl;
    cout << "Berat  : " << p.berat << " kg" << endl;
    cout << "Paket  : " << namaPaket(DAFTAR_PAKET, p.paket) << endl;
    cout << "Status : " << p.status << endl;
    cout << fixed << setprecision(0);
    cout << "Biaya  : Rp " << hitungBiaya(p) << endl;
}

// Menjalankan submenu pengelolaan data pesanan (tahap kerangka).
void menuKelolaPesanan() {
    int pilihan = -1;
    while (pilihan != 0) {
        cout << "\n--- Kelola Pesanan ---" << endl;
        cout << "1. Tambah pesanan" << endl;
        cout << "2. Lihat pesanan (maju)" << endl;
        cout << "3. Lihat pesanan (mundur)" << endl;
        cout << "4. Edit pesanan" << endl;
        cout << "5. Hapus pesanan" << endl;
        cout << "6. Cari pesanan" << endl;
        cout << "0. Kembali" << endl;
        pilihan = bacaAngkaRentang("Pilihan : ", MENU_MIN, MENU_PESANAN_MAX);
        if (pilihan == 1) {
            Pesanan baru;
            bacaInputPesanan(baru);
            cout << "\nData pesanan terbaca (menunggu modul pesanan):" << endl;
            tampilRingkasPesanan(baru);
        } else if (pilihan != 0) {
            cout << "Fitur ini menunggu integrasi modul pesanan (Sigit)." << endl;
        }
    }
}

// Menjalankan submenu antrian cucian (tahap kerangka).
void menuAntrian() {
    int pilihan = -1;
    while (pilihan != 0) {
        cout << "\n--- Antrian Cucian ---" << endl;
        cout << "1. Masukkan pesanan ke antrian" << endl;
        cout << "2. Proses antrian terdepan" << endl;
        cout << "3. Tampilkan antrian" << endl;
        cout << "0. Kembali" << endl;
        pilihan = bacaAngkaRentang("Pilihan : ", MENU_MIN, MENU_ANTRIAN_MAX);
        if (pilihan != 0) {
            cout << "Fitur ini menunggu integrasi modul antrian (Dika)." << endl;
        }
    }
}

// Menampilkan menu utama dan mengarahkan ke modul masing-masing.
int main() {
    int pilihan = -1;
    while (pilihan != 0) {
        cout << "\n=== Sistem Manajemen Laundry Kiloan ===" << endl;
        cout << "1. Kelola pesanan" << endl;
        cout << "2. Antrian cucian" << endl;
        cout << "3. Undo hapus/edit terakhir" << endl;
        cout << "4. Statistik" << endl;
        cout << "0. Keluar" << endl;
        pilihan = bacaAngkaRentang("Pilihan : ", MENU_MIN, MENU_UTAMA_MAX);
        if (pilihan == 1) {
            menuKelolaPesanan();
        } else if (pilihan == 2) {
            menuAntrian();
        } else if (pilihan == 3) {
            cout << "Fitur undo menunggu integrasi modul undo (Raka)." << endl;
        } else if (pilihan == 4) {
            cout << "Fitur statistik menunggu integrasi modul statistik (Raka)." << endl;
        }
    }
    cout << "Terima kasih telah menggunakan program ini." << endl;
    return 0;
}
