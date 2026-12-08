/* file : pesanan.cpp  Implementasi ADT double linked list untuk data pesanan laundry. Pembuat: Dika */

#include "pesanan.h"

#include <cctype>
#include <iomanip>
#include <iostream>

using namespace std;

// lebar kolom tabel pesanan
const int LEBAR_NO = 4;
const int LEBAR_ID = 6;
const int LEBAR_NAMA = 18;
const int LEBAR_BERAT = 11;
const int LEBAR_PAKET = 10;
const int LEBAR_STATUS = 11;
const int LEBAR_GARIS = 72;

/* ================= fungsi bantu (khusus file ini) ================= */

// Mengubah teks jadi huruf kecil semua, biar pencarian tidak beda huruf besar/kecil.
static string hurufKecil(string teks) {
    for (size_t i = 0; i < teks.length(); i++) {
        teks[i] = (char) tolower((unsigned char) teks[i]);
    }
    return teks;
}

static void printHeaderTabel() {
    cout << left << setw(LEBAR_NO) << "No" << setw(LEBAR_ID) << "ID"
         << setw(LEBAR_NAMA) << "Nama" << setw(LEBAR_BERAT) << "Berat(kg)"
         << setw(LEBAR_PAKET) << "Paket" << setw(LEBAR_STATUS) << "Status"
         << "Biaya" << endl;
    cout << string(LEBAR_GARIS, '-') << endl;
}

// Mencetak satu baris tabel untuk pesanan P.
// Format cout disimpan dulu lalu dikembalikan, supaya tampilan modul lain tidak ikut berubah.
static void printBaris(addressPesanan P, int nomor) {
    ios::fmtflags formatLama = cout.flags();
    streamsize presisiLama = cout.precision();

    cout << left << setw(LEBAR_NO) << nomor << setw(LEBAR_ID) << P->info.id
         << setw(LEBAR_NAMA) << P->info.nama.substr(0, LEBAR_NAMA - 1)
         << fixed << setprecision(2) << setw(LEBAR_BERAT) << P->info.berat
         << setw(LEBAR_PAKET) << namaPaket(DAFTAR_PAKET, P->info.paket)
         << setw(LEBAR_STATUS) << P->info.status
         << setprecision(0) << "Rp " << hitungBiaya(P->info) << endl;

    cout.flags(formatLama);
    cout.precision(presisiLama);
}

// Cari nama pakai potongan kata (cariNama = true), cari status harus sama persis (cariNama = false).
// kunci sudah dalam huruf kecil.
static bool cocok(addressPesanan P, string kunci, bool cariNama) {
    if (cariNama) {
        return hurufKecil(P->info.nama).find(kunci) != string::npos;
    }
    return hurufKecil(P->info.status) == kunci;
}

// Menampilkan semua pesanan yang cocok dengan kunci, hasilnya jumlah yang ketemu.
static int tampilHasilCari(listPesanan L, string kunci, bool cariNama) {
    int ketemu = 0;
    addressPesanan P = L.first;
    while (P != Nil) {
        if (cocok(P, kunci, cariNama)) {
            if (ketemu == 0) {
                printHeaderTabel();
            }
            ketemu++;
            printBaris(P, ketemu);
        }
        P = P->next;
    }
    return ketemu;
}

/* ================= primitif ================= */

void createList(listPesanan &L) {
    L.first = Nil;
    L.last = Nil;
}

addressPesanan alokasiPesanan(infotype X) {
    addressPesanan P = new elmPesanan;
    P->info = X;
    P->next = Nil;
    P->prev = Nil;
    return P;
}

void dealokasiPesanan(addressPesanan &P) {
    delete P;
    P = Nil;
}

bool isEmpty(listPesanan L) {
    return L.first == Nil;
}

int nbList(listPesanan L) {
    int jumlah = 0;
    addressPesanan P = L.first;
    while (P != Nil) {
        jumlah++;
        P = P->next;
    }
    return jumlah;
}

/* ================= insert ================= */

void insertFirst(listPesanan &L, addressPesanan P) {
    if (P == Nil) {
        return;
    }
    if (isEmpty(L)) {
        L.first = P;
        L.last = P;
    } else {
        P->next = L.first;
        L.first->prev = P;
        L.first = P;
    }
}

void insertLast(listPesanan &L, addressPesanan P) {
    if (P == Nil) {
        return;
    }
    if (isEmpty(L)) {
        L.first = P;
        L.last = P;
    } else {
        P->prev = L.last;
        L.last->next = P;
        L.last = P;
    }
}

// Kalau Prec elemen terakhir, sama saja dengan insertLast (last harus pindah ke P).
void insertAfter(listPesanan &L, addressPesanan Prec, addressPesanan P) {
    if (Prec == Nil || P == Nil) {
        return;
    }
    if (Prec == L.last) {
        insertLast(L, P);
        return;
    }
    // sambungkan P ke dua tetangganya dulu, baru tetangganya diarahkan ke P
    P->next = Prec->next;
    P->prev = Prec;
    Prec->next->prev = P;
    Prec->next = P;
}

// Sisip sebelum Succ = sisip setelah elemen sebelum Succ.
void insertBefore(listPesanan &L, addressPesanan Succ, addressPesanan P) {
    if (Succ == Nil || P == Nil) {
        return;
    }
    if (Succ == L.first) {
        insertFirst(L, P);
    } else {
        insertAfter(L, Succ->prev, P);
    }
}

bool tambahPesanan(listPesanan &L, infotype X) {
    if (findByID(L, X.id) != Nil) {
        return false;
    }
    insertLast(L, alokasiPesanan(X));
    return true;
}

/* ================= delete ================= */

void deleteFirst(listPesanan &L, addressPesanan &P) {
    P = L.first;
    if (P == Nil) {
        return;
    }
    if (L.first == L.last) {
        L.first = Nil;
        L.last = Nil;
    } else {
        L.first = P->next;
        L.first->prev = Nil;
        P->next = Nil;
    }
}

void deleteLast(listPesanan &L, addressPesanan &P) {
    P = L.last;
    if (P == Nil) {
        return;
    }
    if (L.first == L.last) {
        L.first = Nil;
        L.last = Nil;
    } else {
        L.last = P->prev;
        L.last->next = Nil;
        P->prev = Nil;
    }
}

void deleteAfter(listPesanan &L, addressPesanan Prec, addressPesanan &P) {
    P = Nil;
    if (Prec == Nil || Prec->next == Nil) {
        return;
    }
    if (Prec->next == L.last) {
        deleteLast(L, P);
        return;
    }
    // Prec langsung disambung ke elemen setelah P, lalu P diputus dari list
    P = Prec->next;
    Prec->next = P->next;
    P->next->prev = Prec;
    P->next = Nil;
    P->prev = Nil;
}

// Posisi elemen dicek dulu: elemen pertama pakai deleteFirst, selain itu pakai deleteAfter dari prev-nya.
bool deleteByID(listPesanan &L, int id, addressPesanan &P) {
    P = findByID(L, id);
    if (P == Nil) {
        return false;
    }
    if (P == L.first) {
        deleteFirst(L, P);
    } else {
        deleteAfter(L, P->prev, P);
    }
    return true;
}

void deleteAll(listPesanan &L) {
    addressPesanan P;
    while (!isEmpty(L)) {
        deleteFirst(L, P);
        dealokasiPesanan(P);
    }
}

/* ================= update ================= */

void updateElm(addressPesanan P, string namaBaru, float beratBaru, int paketBaru) {
    if (P == Nil) {
        return;
    }
    P->info.nama = namaBaru;
    P->info.berat = beratBaru;
    P->info.paket = paketBaru;
}

void updateStatus(addressPesanan P, string statusBaru) {
    if (P == Nil) {
        return;
    }
    P->info.status = statusBaru;
}

/* ================= view ================= */

void printInfo(listPesanan L) {
    if (isEmpty(L)) {
        cout << "Belum ada pesanan." << endl;
        return;
    }
    printHeaderTabel();
    int nomor = 1;
    addressPesanan P = L.first;
    while (P != Nil) {
        printBaris(P, nomor);
        nomor++;
        P = P->next;
    }
}

// Mulai dari last lalu jalan mundur lewat prev, ini yang membedakan DLL dengan single list.
void printInfoMundur(listPesanan L) {
    if (isEmpty(L)) {
        cout << "Belum ada pesanan." << endl;
        return;
    }
    printHeaderTabel();
    int nomor = 1;
    addressPesanan P = L.last;
    while (P != Nil) {
        printBaris(P, nomor);
        nomor++;
        P = P->prev;
    }
}

/* ================= search ================= */


addressPesanan findByID(listPesanan L, int id) {
    addressPesanan P = L.first;
    while (P != Nil && P->info.id != id) {
        P = P->next;
    }
    return P;
}

int findByNama(listPesanan L, string kataKunci) {
    int ketemu = tampilHasilCari(L, hurufKecil(kataKunci), true);
    if (ketemu == 0) {
        cout << "Tidak ada pesanan dengan nama \"" << kataKunci << "\"." << endl;
    }
    return ketemu;
}

int findByStatus(listPesanan L, string status) {
    int ketemu = tampilHasilCari(L, hurufKecil(status), false);
    if (ketemu == 0) {
        cout << "Tidak ada pesanan dengan status \"" << status << "\"." << endl;
    }
    return ketemu;
}