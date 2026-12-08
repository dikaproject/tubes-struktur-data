/* file : undo.h  ADT stack untuk undo hapus/edit pesanan terakhir. Pembuat: Raka */

#ifndef UNDO_H
#define UNDO_H

#include "laundry.h"

const int AKSI_HAPUS = 1;
const int AKSI_EDIT = 2;

/* satu catatan aksi: jenisnya dan data pesanan sebelum dihapus/diedit */
struct AksiUndo {
    int jenis;
    Pesanan data;
};

typedef struct elmUndo *addressUndo;

struct elmUndo {
    AksiUndo info;
    addressUndo next;
};

/* stack kosong kalau Top = Nil */
struct stackUndo {
    addressUndo Top;
};

/* primitif */
void createStack(stackUndo &S);
bool isEmpty(stackUndo S);
addressUndo alokasiUndo(AksiUndo X);
void dealokasiUndo(addressUndo &P);

/* push di Top, pop melepas Top (dealokasi oleh pemanggil, Nil kalau kosong) */
void push(stackUndo &S, addressUndo P);
addressUndo pop(stackUndo &S);

addressUndo peek(stackUndo S);  /* elemen Top tanpa melepas, Nil kalau kosong */
void viewStack(stackUndo S);    /* dari Top ke bawah */
int nbStack(stackUndo S);
void delAllStack(stackUndo &S);

#endif