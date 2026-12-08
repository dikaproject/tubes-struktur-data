/* file : statistik.cpp  Implementasi perhitungan statistik pesanan. Pembuat: Raka */

#include "statistik.h"

#include <iomanip>
#include <iostream>

using namespace std;

int totalPesanan(listPesanan L) {
    return nbList(L);
}

float totalPendapatan(listPesanan L) {
    float total = 0;
    addressPesanan P = L.first;
    while (P != Nil) {
        total += hitungBiaya(P->info);
        P = P->next;
    }
    return total;
}

float rataRataBerat(listPesanan L) {
    int jumlah = nbList(L);
    if (jumlah == 0) {
        return 0;  // list kosong, hindari bagi nol
    }
    float totalBerat = 0;
    addressPesanan P = L.first;
    while (P != Nil) {
        totalBerat += P->info.berat;
        P = P->next;
    }
    return totalBerat / jumlah;
}

// Elemen pertama dianggap terberat dulu, lalu dibandingkan dengan sisanya.
addressPesanan pesananTerberat(listPesanan L) {
    addressPesanan hasil = L.first;
    addressPesanan P = L.first;
    while (P != Nil) {
        if (P->info.berat > hasil->info.berat) {
            hasil = P;
        }
        P = P->next;
    }
    return hasil;
}

addressPesanan pesananTeringan(listPesanan L) {
    addressPesanan hasil = L.first;
    addressPesanan P = L.first;
    while (P != Nil) {
        if (P->info.berat < hasil->info.berat) {
            hasil = P;
        }
        P = P->next;
    }
    return hasil;
}

void jumlahPerPaket(listPesanan L, int hasil[]) {
    for (int i = 0; i < JUMLAH_PAKET; i++) {
        hasil[i] = 0;
    }
    addressPesanan P = L.first;
    while (P != Nil) {
        // paket di luar daftar tidak dihitung supaya tidak keluar batas array
        if (P->info.paket >= 0 && P->info.paket < JUMLAH_PAKET) {
            hasil[P->info.paket]++;
        }
        P = P->next;
    }
}

// Mencetak satu baris "label : ID, nama, berat" untuk pesanan P.
static void tampilPesananEkstrem(string label, addressPesanan P) {
    cout << label << " : " << P->info.nama << " (ID " << P->info.id << ", "
         << P->info.berat << " kg)" << endl;
}

void tampilStatistik(listPesanan L) {
    if (isEmpty(L)) {
        cout << "Belum ada data pesanan untuk dihitung." << endl;
        return;
    }
    ios::fmtflags formatLama = cout.flags();
    streamsize presisiLama = cout.precision();
    cout << fixed << setprecision(2);

    cout << "Total pesanan       : " << totalPesanan(L) << endl;
    cout << "Total pendapatan    : Rp " << setprecision(0) << totalPendapatan(L) << endl;
    cout << setprecision(2);
    cout << "Rata-rata berat     : " << rataRataBerat(L) << " kg" << endl;
    tampilPesananEkstrem("Pesanan terberat   ", pesananTerberat(L));
    tampilPesananEkstrem("Pesanan teringan   ", pesananTeringan(L));

    int perPaket[JUMLAH_PAKET];
    jumlahPerPaket(L, perPaket);
    cout << "Jumlah per paket    :" << endl;
    for (int i = 0; i < JUMLAH_PAKET; i++) {
        cout << "  " << left << setw(10) << namaPaket(DAFTAR_PAKET, i) << ": " << perPaket[i] << endl;
    }

    cout.flags(formatLama);
    cout.precision(presisiLama);
}