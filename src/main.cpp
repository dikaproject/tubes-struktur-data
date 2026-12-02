/*
 * ============================================================================
 *  File        : main.cpp
 *  Proyek      : Sistem Manajemen Laundry Kiloan
 *  Pembuat     : Serlin
 *  Deskripsi   : Program utama. Menampilkan menu dan menyatukan semua modul
 *                (pesanan, antrian, undo, statistik).
 * ============================================================================
 */

#include <iostream>

#include "laundry.h"
#include "pesanan.h"
#include "antrian.h"
#include "undo.h"
#include "statistik.h"

/*
 * Tujuan    : titik masuk program.
 * Parameter : -
 * Return    : 0 jika program selesai normal.
 */
int main() {
    // TODO (Serlin): ganti dengan menu utama:
    //   1. Kelola pesanan (tambah, lihat, edit, hapus, cari)  -> pesanan.h
    //   2. Antrian cucian (masuk, proses, tampil)             -> antrian.h
    //   3. Undo hapus/edit terakhir                           -> undo.h
    //   4. Statistik                                          -> statistik.h
    //   0. Keluar
    std::cout << "Sistem Manajemen Laundry Kiloan\n";
    std::cout << "(kerangka proyek, menu belum dibuat)\n";
    return 0;
}
