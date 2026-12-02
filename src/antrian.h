/*
 * ============================================================================
 *  File        : antrian.h
 *  Proyek      : Sistem Manajemen Laundry Kiloan
 *  Pembuat     : Sigit
 *  Struktur    : Queue
 *  Deskripsi   : Antrian cucian yang diproses berdasarkan urutan masuk
 *                (FIFO). Pesanan baru masuk di belakang antrian, pesanan
 *                paling depan diproses lebih dulu lalu statusnya menjadi
 *                "Selesai".
 * ============================================================================
 */

#ifndef ANTRIAN_H
#define ANTRIAN_H

#include "laundry.h"

/*
 * TODO (Sigit): daftar operasi yang harus ada (kelengkapan materi Queue):
 *   - struktur queue (front dan rear)
 *   - isEmpty : cek antrian kosong
 *   - enqueue : pesanan baru masuk di belakang antrian
 *   - dequeue : proses pesanan paling depan (FIFO), ubah status jadi "Selesai"
 *   - peek    : lihat pesanan paling depan tanpa mengeluarkannya
 *   - tampil  : tampilkan seluruh isi antrian
 *   - jumlah  : hitung banyak pesanan dalam antrian
 *
 * Koordinasi: status pesanan yang diubah jadi "Selesai" harus ikut berubah
 * di daftar pesanan milik Dika (pesanan.h).
 */

#endif /* ANTRIAN_H */
