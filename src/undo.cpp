/* file : undo.cpp  Implementasi ADT stack untuk fitur undo hapus/edit. Pembuat: Raka */

#include "undo.h"

#include <iomanip>
#include <iostream>

using namespace std;

// lebar kolom tabel riwayat undo
const int LEBAR_NO = 4;
const int LEBAR_AKSI = 8;
const int LEBAR_ID = 6;
const int LEBAR_GARIS = 40;

/* ================= primitif ================= */

void createStack(stackUndo &S) {
    S.Top = Nil;
}

bool isEmpty(stackUndo S) {
    return S.Top == Nil;
}

addressUndo alokasiUndo(AksiUndo X) {
    addressUndo P = new elmUndo;
    P->info = X;
    P->next = Nil;
    return P;
}

void dealokasiUndo(addressUndo &P) {
    delete P;
    P = Nil;
}

/* ================= push dan pop ================= */

// Sama dengan insert first, elemen baru jadi Top.
void push(stackUndo &S, addressUndo P) {
    if (P == Nil) {
        return;
    }
    P->next = S.Top;
    S.Top = P;
}

// Sama dengan delete first, yang keluar selalu aksi paling baru (LIFO).
addressUndo pop(stackUndo &S) {
    addressUndo P = S.Top;
    if (P != Nil) {
        S.Top = P->next;
        P->next = Nil;
    }
    return P;
}

/* ================= peek, view, hitung ================= */

addressUndo peek(stackUndo S) {
    return S.Top;
}

static string namaAksi(int jenis) {
    if (jenis == AKSI_HAPUS) {
        return "HAPUS";
    }
    if (jenis == AKSI_EDIT) {
        return "EDIT";
    }
    return "-";
}

void viewStack(stackUndo S) {
    if (isEmpty(S)) {
        cout << "Tidak ada aksi yang bisa di-undo." << endl;
        return;
    }
    cout << left << setw(LEBAR_NO) << "No" << setw(LEBAR_AKSI) << "Aksi"
         << setw(LEBAR_ID) << "ID" << "Nama" << endl;
    cout << string(LEBAR_GARIS, '-') << endl;

    int nomor = 1;
    addressUndo P = S.Top;
    while (P != Nil) {
        cout << left << setw(LEBAR_NO) << nomor
             << setw(LEBAR_AKSI) << namaAksi(P->info.jenis)
             << setw(LEBAR_ID) << P->info.data.id << P->info.data.nama << endl;
        nomor++;
        P = P->next;
    }
}

int nbStack(stackUndo S) {
    int jumlah = 0;
    addressUndo P = S.Top;
    while (P != Nil) {
        jumlah++;
        P = P->next;
    }
    return jumlah;
}

void delAllStack(stackUndo &S) {
    addressUndo P;
    while (!isEmpty(S)) {
        P = pop(S);
        dealokasiUndo(P);
    }
}