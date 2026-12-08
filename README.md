# Sistem Manajemen Laundry Kiloan

Tugas Besar Algoritma dan Struktur Data (dosen pengampu: Wahyu Andi Saputra, M.Eng.).

Sistem informasi sederhana untuk mengelola pesanan laundry kiloan: data pesanan (ID, nama, berat, paket, status), antrian cucian, undo hapus/edit, dan statistik.

## Struktur data yang dipakai (4 dari 8 kompetensi)

| Struktur data | Dipakai untuk | File |
|---|---|---|
| Array & Pointer | Daftar paket dan harga (Reguler, Express, Kilat), struct Pesanan, integrasi menu | `src/laundry.h`, `src/main.cpp` |
| Double Linked List | Data pesanan: CRUD + Search | `src/pesanan.h/.cpp` |
| Queue | Antrian cucian, diproses FIFO | `src/antrian.h/.cpp` |
| Stack | Undo hapus/edit terakhir | `src/undo.h/.cpp` |

Statistik (total pendapatan, rata-rata berat, pesanan terberat/teringan, jumlah per paket) ada di `src/statistik.h/.cpp`.

## Struktur folder

```
src/          kode program (satu pasang .h/.cpp per modul)
laporan/      isi laporan, satu file per bagian wajib
ppt/          bahan presentasi
screenshot/   screenshot output program
```

## Cara menjalankan

Butuh CMake dan compiler C++ (MSVC atau MinGW). Klik dua kali `Jalankan.cmd`, atau:

```
cmake -S . -B build
cmake --build build --config Release
build\bin\laundry.exe
```

## Aturan kode

- Tiap file diawali satu baris komentar berisi nama file, deskripsi singkat, dan nama pembuat, contoh: `/* file : pesanan.h  ADT double linked list untuk data pesanan laundry. Pembuat: Dika */`.
- Tiap fungsi diberi komentar singkat bergaya modul praktikum dengan `I.S.` (kondisi awal) dan `F.S.` (kondisi akhir). Fungsi yang sudah jelas dari namanya tidak perlu komentar (penilaian Script & Dokumentasi 40%).
- Tiap anggota hanya meng-commit modulnya sendiri. Jika perlu mengubah `laundry.h`, kabari anggota lain karena file itu dipakai semua modul.

## Anggota tim dan kontribusi

| Nama | Persentase | Pekerjaan |
|---|---|---|
| Serlin | 25% | Array & Pointer (struct Pesanan, array paket dan harga), menu utama dan integrasi modul di `main.cpp`, PPT, referensi |
| Dika | 25% | Double Linked List (`pesanan`): CRUD dan Search, video (bagian penjelasan logika) |
| Raka | 25% | Stack (`undo`), statistik, bagian implementasi laporan (screenshot output dan penjelasan) |
| Sigit | 25% | Queue (`antrian`), flowchart sistem, deskripsi sistem |
