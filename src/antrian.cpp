/* file : antrian.cpp  Implementasi ADT queue untuk antrian cucian. Pembuat: Sigit */

#include "antrian.h"

#include <iomanip>
#include <iostream>

using namespace std;

// lebar kolom tabel antrian
const int LEBAR_NO = 4;
const int LEBAR_ID = 6;
const int LEBAR_NAMA = 18;
const int LEBAR_PAKET = 10;
const int LEBAR_GARIS = 50;

/* ================= primitif ================= */

void createQueue(antrian &Q) {
    Q.head = Nil;
    Q.tail = Nil;
}

bool isEmpty(antrian Q) {
    return Q.head == Nil;
}

addressAntrian alokasiAntrian(infotype X) {
    addressAntrian P = new elmAntrian;
    P->info = X;
    P->next = Nil;
    return P;
}

void dealokasiAntrian(addressAntrian &P) {
    delete P;
    P = Nil;
}

/* ================= insert dan delete ================= */

// Pesanan baru selalu masuk di belakang (tail).
void insert(antrian &Q, addressAntrian P) {
    if (P == Nil) {
        return;
    }
    if (isEmpty(Q)) {
        Q.head = P;
        Q.tail = P;
    } else {
        Q.tail->next = P;
        Q.tail = P;
    }
}

// Yang keluar selalu elemen paling depan (head), jadi urutannya FIFO.
void deleteQ(antrian &Q, addressAntrian &P) {
    P = Q.head;
    if (P == Nil) {
        return;
    }
    if (Q.head == Q.tail) {
        Q.head = Nil;
        Q.tail = Nil;
    } else {
        Q.head = P->next;
        P->next = Nil;
    }
}

// Yang diubah statusnya hanya salinan di hasil, status di list pesanan diubah pemanggil.
bool prosesAntrian(antrian &Q, Pesanan &hasil) {
    addressAntrian P;
    deleteQ(Q, P);
    if (P == Nil) {
        return false;
    }
    hasil = P->info;
    hasil.status = STATUS_SELESAI;
    dealokasiAntrian(P);
    return true;
}

/* ================= peek, view, hitung ================= */

addressAntrian peek(antrian Q) {
    return Q.head;
}

void printInfo(antrian Q) {
    if (isEmpty(Q)) {
        cout << "Antrian kosong." << endl;
        return;
    }
    ios::fmtflags formatLama = cout.flags();
    streamsize presisiLama = cout.precision();

    cout << left << setw(LEBAR_NO) << "No" << setw(LEBAR_ID) << "ID"
         << setw(LEBAR_NAMA) << "Nama" << setw(LEBAR_PAKET) << "Paket"
         << "Berat(kg)" << endl;
    cout << string(LEBAR_GARIS, '-') << endl;

    int nomor = 1;
    addressAntrian P = Q.head;
    while (P != Nil) {
        cout << left << setw(LEBAR_NO) << nomor << setw(LEBAR_ID) << P->info.id
             << setw(LEBAR_NAMA) << P->info.nama.substr(0, LEBAR_NAMA - 1)
             << setw(LEBAR_PAKET) << namaPaket(DAFTAR_PAKET, P->info.paket)
             << fixed << setprecision(2) << P->info.berat << endl;
        nomor++;
        P = P->next;
    }

    cout.flags(formatLama);
    cout.precision(presisiLama);
}

int nbList(antrian Q) {
    int jumlah = 0;
    addressAntrian P = Q.head;
    while (P != Nil) {
        jumlah++;
        P = P->next;
    }
    return jumlah;
}

void delAll(antrian &Q) {
    addressAntrian P;
    while (!isEmpty(Q)) {
        deleteQ(Q, P);
        dealokasiAntrian(P);
    }
}