/* file : laundry.cpp  Implementasi daftar paket dan operasi array pointer. Pembuat: Serlin */

#include "laundry.h"
#include <iostream>
#include <iomanip>

// asumsi tarif laundry kiloan per kg dalam rupiah
extern const Paket DAFTAR_PAKET[JUMLAH_PAKET] = {
    {"Reguler", 6000},
    {"Express", 9000},
    {"Kilat", 12000}
};

// I.S. daftar berisi data paket sebanyak jumlah.
// F.S. seluruh nama dan harga paket tampil ke layar lewat pointer.
void tampilDaftarPaket(const Paket daftar[], int jumlah) {
    if (daftar == Nil || jumlah <= 0) {
        cout << "Daftar paket kosong." << endl;
        return;
    }
    const Paket *P = daftar;
    cout << left << setw(4) << "No" << setw(12) << "Paket" << "Harga/kg" << endl;
    for (int i = 0; i < jumlah; i++) {
        cout << left << setw(4) << (i + 1)
             << setw(12) << (P + i)->nama
             << "Rp " << (P + i)->hargaPerKg << endl;
    }
}

// Mengembalikan harga per kg paket pada indeks tertentu lewat pointer, atau 0 jika indeks tidak valid.
int hargaPaket(const Paket *daftar, int indeksPaket) {
    if (daftar == Nil || indeksPaket < 0 || indeksPaket >= JUMLAH_PAKET) {
        return 0;
    }
    const Paket *P = daftar + indeksPaket;
    return P->hargaPerKg;
}

// Mengembalikan nama paket pada indeks tertentu, atau "-" jika indeks tidak valid.
string namaPaket(const Paket *daftar, int indeksPaket) {
    if (daftar == Nil || indeksPaket < 0 || indeksPaket >= JUMLAH_PAKET) {
        return "-";
    }
    const Paket *P = daftar + indeksPaket;
    return P->nama;
}

// Menghitung total biaya pesanan dari berat dikali harga paket.
float hitungBiaya(const Pesanan &p) {
    if (p.berat <= 0) {
        return 0.0f;
    }
    int harga = hargaPaket(DAFTAR_PAKET, p.paket);
    return p.berat * harga;
}

// I.S. P dan Q menunjuk ke data Pesanan yang valid.
// F.S. isi data yang ditunjuk P dan Q saling bertukar.
void tukarPesanan(Pesanan *P, Pesanan *Q) {
    if (P == Nil || Q == Nil || P == Q) {
        return;
    }
    Pesanan simpan = *P;
    *P = *Q;
    *Q = simpan;
}
