/* file : laundry.h  Definisi data pesanan, daftar paket, dan fungsi bantu array pointer. Pembuat: Serlin */

#ifndef LAUNDRY_H
#define LAUNDRY_H

#include <string>
using namespace std;

#define Nil NULL

const int JUMLAH_PAKET = 3;

const string STATUS_MENUNGGU = "Menunggu";
const string STATUS_DIPROSES = "Diproses";
const string STATUS_SELESAI = "Selesai";

struct Paket {
    string nama;
    int hargaPerKg;
};

struct Pesanan {
    int id;
    string nama;
    float berat;
    int paket;
    string status;
};

typedef Pesanan infotype;

// asumsi harga per kg untuk masing-masing paket
extern const Paket DAFTAR_PAKET[JUMLAH_PAKET];

// I.S. daftar berisi data paket sebanyak jumlah.
// F.S. seluruh nama dan harga paket tampil ke layar lewat pointer.
void tampilDaftarPaket(const Paket daftar[], int jumlah);

// Mengembalikan harga per kg paket pada indeks tertentu lewat pointer, atau 0 jika indeks tidak valid.
int hargaPaket(const Paket *daftar, int indeksPaket);

// Mengembalikan nama paket pada indeks tertentu, atau "-" jika indeks tidak valid.
string namaPaket(const Paket *daftar, int indeksPaket);

// Menghitung total biaya pesanan dari berat dikali harga paket.
float hitungBiaya(const Pesanan &p);

// I.S. P dan Q menunjuk ke data Pesanan yang valid.
// F.S. isi data yang ditunjuk P dan Q saling bertukar.
void tukarPesanan(Pesanan *P, Pesanan *Q);

#endif
