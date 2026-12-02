/*
 * ============================================================================
 *  File        : undo.h
 *  Proyek      : Sistem Manajemen Laundry Kiloan
 *  Pembuat     : Raka
 *  Struktur    : Stack
 *  Deskripsi   : Fitur undo untuk aksi hapus atau edit terakhir. Setiap
 *                aksi disimpan ke stack (LIFO), lalu undo mengembalikan aksi
 *                yang paling baru.
 * ============================================================================
 */

#ifndef UNDO_H
#define UNDO_H

#include "laundry.h"

/*
 * TODO (Raka): daftar operasi yang harus ada (kelengkapan materi Stack):
 *   - struktur stack (top)
 *   - isEmpty : cek stack kosong
 *   - push    : simpan aksi hapus/edit beserta data pesanan sebelumnya
 *   - pop     : ambil aksi terakhir untuk di-undo
 *   - peek    : lihat aksi terakhir tanpa mengeluarkannya
 *   - tampil  : tampilkan riwayat aksi yang bisa di-undo
 *
 * Koordinasi: undo hapus mengembalikan node ke daftar pesanan milik Sigit
 * (pesanan.h), undo edit mengembalikan data lama.
 */

#endif /* UNDO_H */
