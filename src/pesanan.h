/* file : pesanan.h  ADT double linked list untuk data pesanan laundry. Pembuat: Dika */

#ifndef PESANAN_H
#define PESANAN_H

#include "laundry.h"

typedef struct elmPesanan *addressPesanan;

struct elmPesanan {
    infotype info;
    addressPesanan next;
    addressPesanan prev;
};

/* list kosong kalau first = Nil */
struct listPesanan {
    addressPesanan first;
    addressPesanan last;
};

/* primitif */
void createList(listPesanan &L);
addressPesanan alokasiPesanan(infotype X);
void dealokasiPesanan(addressPesanan &P);
bool isEmpty(listPesanan L);
int nbList(listPesanan L);

/* insert */
void insertFirst(listPesanan &L, addressPesanan P);
void insertLast(listPesanan &L, addressPesanan P);
void insertAfter(listPesanan &L, addressPesanan Prec, addressPesanan P);
void insertBefore(listPesanan &L, addressPesanan Succ, addressPesanan P);
bool tambahPesanan(listPesanan &L, infotype X);  /* false kalau ID sudah ada */

/* delete: elemen hanya dilepas dan dikembalikan lewat P, dealokasi oleh pemanggil */
void deleteFirst(listPesanan &L, addressPesanan &P);
void deleteLast(listPesanan &L, addressPesanan &P);
void deleteAfter(listPesanan &L, addressPesanan Prec, addressPesanan &P);
bool deleteByID(listPesanan &L, int id, addressPesanan &P);  /* false kalau ID tidak ada */
void deleteAll(listPesanan &L);  /* lepas dan dealokasi semua elemen */

/* update: ID tidak bisa diubah */
void updateElm(addressPesanan P, string namaBaru, float beratBaru, int paketBaru);
void updateStatus(addressPesanan P, string statusBaru);

/* view */
void printInfo(listPesanan L);        /* first -> last */
void printInfoMundur(listPesanan L);  /* last -> first */

/* search: findByNama dan findByStatus menampilkan hasilnya dan mengembalikan jumlahnya */
addressPesanan findByID(listPesanan L, int id);
int findByNama(listPesanan L, string kataKunci);
int findByStatus(listPesanan L, string status);

#endif
