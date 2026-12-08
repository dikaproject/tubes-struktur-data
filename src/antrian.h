/* file : antrian.h  ADT queue (linked list) untuk antrian cucian, urutan FIFO. Pembuat: Sigit */

#ifndef ANTRIAN_H
#define ANTRIAN_H

#include "laundry.h"

typedef struct elmAntrian *addressAntrian;

struct elmAntrian {
    infotype info;  /* salinan data pesanan */
    addressAntrian next;
};

/* antrian kosong kalau head = Nil */
struct antrian {
    addressAntrian head;
    addressAntrian tail;
};

/* primitif */
void createQueue(antrian &Q);
bool isEmpty(antrian Q);
addressAntrian alokasiAntrian(infotype X);
void dealokasiAntrian(addressAntrian &P);

/* masuk di tail, keluar dari head (dilepas saja, dealokasi oleh pemanggil) */
void insert(antrian &Q, addressAntrian P);
void deleteQ(antrian &Q, addressAntrian &P);

/* keluarkan pesanan terdepan, statusnya jadi "Selesai". false kalau antrian kosong */
bool prosesAntrian(antrian &Q, Pesanan &hasil);

addressAntrian peek(antrian Q);  /* elemen head tanpa mengeluarkan, Nil kalau kosong */
void printInfo(antrian Q);
int nbList(antrian Q);
void delAll(antrian &Q);

#endif
