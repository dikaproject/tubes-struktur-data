/* file : statistik.h  Statistik dasar dari data pesanan (counting, total, rata-rata, min, max). Pembuat: Raka */

#ifndef STATISTIK_H
#define STATISTIK_H

#include "laundry.h"
#include "pesanan.h"

/* semua fungsi hanya membaca list, tidak mengubahnya */
int totalPesanan(listPesanan L);
float totalPendapatan(listPesanan L);
float rataRataBerat(listPesanan L);  /* 0 kalau list kosong */

/* Nil kalau list kosong, kalau ada berat yang sama yang diambil yang pertama */
addressPesanan pesananTerberat(listPesanan L);
addressPesanan pesananTeringan(listPesanan L);

/* hasil[i] = jumlah pesanan paket ke-i, ukuran array JUMLAH_PAKET */
void jumlahPerPaket(listPesanan L, int hasil[]);

void tampilStatistik(listPesanan L);

#endif