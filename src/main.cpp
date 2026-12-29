/* file : main.cpp  Program utama dan menu integrasi Sistem Manajemen Laundry Kiloan. Pembuat: Serlin */

#include <iostream>
#include <iomanip>
#include <limits>
#include <string>

#include "laundry.h"
#include "pesanan.h"
#include "antrian.h"
#include "undo.h"
#include "statistik.h"

using namespace std;

const int MENU_MIN = 0;
const int MENU_UTAMA_MAX = 4;
const int MENU_PESANAN_MAX = 6;
const int MENU_CARI_MAX = 3;
const int MENU_STATUS_MAX = 2;
const int MENU_ANTRIAN_MAX = 3;
const int PAKET_MIN = 1;
const int STATUS_MIN = 1;
const float BERAT_MIN = 0.1f;
const float BERAT_MAKS = 100.0f;

// Membersihkan status gagal dan sisa karakter sampai baris baru.
void bersihkanInput() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

// Membaca sisa baris setelah input angka; true jika hanya spasi, tab, atau \r.
bool sisaBarisKosong() {
    string sisa;
    getline(cin, sisa);
    for (size_t i = 0; i < sisa.length(); i++) {
        if (sisa[i] != ' ' && sisa[i] != '\t' && sisa[i] != '\r') {
            return false;
        }
    }
    return true;
}

// Membaca bilangan bulat dalam rentang [minNilai, maxNilai], false jika input habis.
bool bacaAngkaRentang(const string &prompt, int minNilai, int maxNilai, int &hasil) {
    while (true) {
        cout << prompt;
        if (cin >> hasil) {
            if (sisaBarisKosong() && hasil >= minNilai && hasil <= maxNilai) {
                return true;
            }
            cout << "Input tidak valid. Masukkan angka " << minNilai << " sampai " << maxNilai << "." << endl;
            continue;
        }
        if (cin.eof()) {
            return false;
        }
        cout << "Input tidak valid. Masukkan angka " << minNilai << " sampai " << maxNilai << "." << endl;
        bersihkanInput();
    }
}

// Membaca ID pesanan berupa bilangan bulat positif, false jika input habis.
bool bacaIdValid(const string &prompt, int &hasil) {
    while (true) {
        cout << prompt;
        if (cin >> hasil) {
            if (sisaBarisKosong() && hasil > 0) {
                return true;
            }
            cout << "ID harus berupa bilangan bulat positif." << endl;
            continue;
        }
        if (cin.eof()) {
            return false;
        }
        cout << "ID harus berupa bilangan bulat positif." << endl;
        bersihkanInput();
    }
}

// Membaca berat cucian dalam kg antara lebih dari 0 sampai BERAT_MAKS, false jika input habis.
bool bacaBeratValid(float &hasil) {
    while (true) {
        cout << "Berat cucian (kg) : ";
        if (cin >> hasil) {
            if (!sisaBarisKosong() || hasil <= 0.0f) {
                cout << "Berat harus angka, pakai titik untuk desimal (contoh 1.5)." << endl;
                continue;
            }
            if (hasil < BERAT_MIN) {
                cout << "Berat minimal 0.1 kg." << endl;
                continue;
            }
            if (hasil > BERAT_MAKS) {
                cout << "Berat maksimal 100 kg." << endl;
                continue;
            }
            return true;
        }
        if (cin.eof()) {
            return false;
        }
        cout << "Berat harus angka, pakai titik untuk desimal (contoh 1.5)." << endl;
        bersihkanInput();
    }
}

// Membaca teks satu baris yang tidak boleh kosong atau hanya spasi, false jika input habis.
bool bacaTeksWajib(const string &prompt, string &hasil) {
    while (true) {
        cout << prompt;
        if (!getline(cin, hasil)) {
            return false;
        }
        bool adaIsi = false;
        for (size_t i = 0; i < hasil.length(); i++) {
            if (hasil[i] != ' ' && hasil[i] != '\t' && hasil[i] != '\r') {
                adaIsi = true;
                break;
            }
        }
        if (adaIsi) {
            return true;
        }
        cout << "Input tidak boleh kosong." << endl;
    }
}

// Membaca nama yang harus mengandung huruf dan tidak boleh ada angka, false jika input habis.
bool bacaNamaValid(const string &prompt, string &hasil) {
    while (true) {
        if (!bacaTeksWajib(prompt, hasil)) {
            return false;
        }
        bool adaHuruf = false;
        bool adaAngka = false;
        for (size_t i = 0; i < hasil.length(); i++) {
            if (hasil[i] >= '0' && hasil[i] <= '9') {
                adaAngka = true;
            } else if ((hasil[i] >= 'a' && hasil[i] <= 'z') || (hasil[i] >= 'A' && hasil[i] <= 'Z')) {
                adaHuruf = true;
            }
        }
        if (adaHuruf && !adaAngka) {
            return true;
        }
        cout << "Nama harus berupa huruf dan tidak boleh ada angka." << endl;
    }
}

// I.S. sembarang. F.S. hasil terisi data pesanan baru berstatus Menunggu.
bool bacaInputPesanan(Pesanan &hasil) {
    if (!bacaIdValid("ID Pesanan        : ", hasil.id)) {
        return false;
    }
    if (!bacaNamaValid("Nama pelanggan    : ", hasil.nama) || !bacaBeratValid(hasil.berat)) {
        return false;
    }
    tampilDaftarPaket(DAFTAR_PAKET, JUMLAH_PAKET);
    int pilihanPaket = 0;
    if (!bacaAngkaRentang("Pilih paket (1-3) : ", PAKET_MIN, JUMLAH_PAKET, pilihanPaket)) {
        return false;
    }
    hasil.paket = pilihanPaket - PAKET_MIN;
    hasil.status = STATUS_MENUNGGU;
    return true;
}

// Memilih status pencarian lewat nomor supaya tidak salah ketik.
bool bacaStatusCari(string &hasil) {
    cout << "1. " << STATUS_MENUNGGU << endl;
    cout << "2. " << STATUS_SELESAI << endl;
    int pilihan = 0;
    if (!bacaAngkaRentang("Pilih status (1-2) : ", STATUS_MIN, MENU_STATUS_MAX, pilihan)) {
        return false;
    }
    if (pilihan == 1) {
        hasil = STATUS_MENUNGGU;
    } else {
        hasil = STATUS_SELESAI;
    }
    return true;
}

// Menampilkan detail singkat satu pesanan beserta biayanya.
void tampilRingkasPesanan(const Pesanan &p) {
    ios::fmtflags formatLama = cout.flags();
    streamsize presisiLama = cout.precision();
    cout << fixed << setprecision(2);
    cout << "ID     : " << p.id << endl;
    cout << "Nama   : " << p.nama << endl;
    cout << "Berat  : " << p.berat << " kg" << endl;
    cout << "Paket  : " << namaPaket(DAFTAR_PAKET, p.paket) << endl;
    cout << "Status : " << p.status << endl;
    cout << setprecision(0);
    cout << "Biaya  : Rp " << hitungBiaya(p) << endl;
    cout.flags(formatLama);
    cout.precision(presisiLama);
}

// Mengecek apakah pesanan dengan ID tertentu sudah ada di dalam antrian.
bool adaDiAntrian(antrian Q, int id) {
    addressAntrian P = Q.head;
    while (P != Nil) {
        if (P->info.id == id) {
            return true;
        }
        P = P->next;
    }
    return false;
}

// Menyamakan salinan data pesanan di antrian jika ID-nya cocok.
void sinkronkanAntrian(antrian Q, const Pesanan &data) {
    addressAntrian P = Q.head;
    while (P != Nil) {
        if (P->info.id == data.id) {
            P->info = data;
        }
        P = P->next;
    }
}

// Mengecek apakah ID pesanan masih tercatat di stack riwayat undo.
bool adaDiRiwayat(stackUndo S, int id) {
    addressUndo P = S.Top;
    while (P != Nil) {
        if (P->info.data.id == id) {
            return true;
        }
        P = P->next;
    }
    return false;
}

// Menambah pesanan baru ke daftar dan otomatis memasukkan salinannya ke antrian.
void prosesTambah(listPesanan &daftar, antrian &antrianCucian, stackUndo riwayat) {
    Pesanan baru;
    if (!bacaInputPesanan(baru)) {
        return;
    }
    if (adaDiAntrian(antrianCucian, baru.id) || adaDiRiwayat(riwayat, baru.id) || !tambahPesanan(daftar, baru)) {
        cout << "ID sudah dipakai atau masih tercatat di antrian/riwayat undo." << endl;
        return;
    }
    insert(antrianCucian, alokasiAntrian(baru));
    cout << "\nPesanan berhasil ditambahkan dan masuk ke antrian:" << endl;
    tampilRingkasPesanan(baru);
}

// Membaca nama, berat, dan paket baru saat mengubah data pesanan.
bool bacaDataEdit(string &namaBaru, float &beratBaru, int &paketBaru) {
    if (!bacaNamaValid("Nama baru         : ", namaBaru) || !bacaBeratValid(beratBaru)) {
        return false;
    }
    tampilDaftarPaket(DAFTAR_PAKET, JUMLAH_PAKET);
    int pilihanPaket = 0;
    if (!bacaAngkaRentang("Pilih paket (1-3) : ", PAKET_MIN, JUMLAH_PAKET, pilihanPaket)) {
        return false;
    }
    paketBaru = pilihanPaket - PAKET_MIN;
    return true;
}

// Mengubah nama, berat, dan paket pesanan berdasarkan ID sambil menyimpan data lama ke undo.
void prosesEdit(listPesanan &daftar, antrian &antrianCucian, stackUndo &riwayat) {
    int id = 0;
    if (!bacaIdValid("ID pesanan yang diedit : ", id)) {
        return;
    }
    addressPesanan P = findByID(daftar, id);
    if (P == Nil) {
        cout << "Pesanan dengan ID " << id << " tidak ditemukan." << endl;
        return;
    }
    string namaBaru;
    float beratBaru = 0.0f;
    int paketBaru = 0;
    if (!bacaDataEdit(namaBaru, beratBaru, paketBaru)) {
        return;
    }
    // simpan data lama ke stack sebelum diubah supaya bisa di-undo
    AksiUndo catatan = {AKSI_EDIT, P->info};
    push(riwayat, alokasiUndo(catatan));
    updateElm(P, namaBaru, beratBaru, paketBaru);
    sinkronkanAntrian(antrianCucian, P->info);
    cout << "Pesanan berhasil diperbarui." << endl;
}

// Menghapus pesanan berdasarkan ID dan menyimpan datanya ke stack undo sebelum dealokasi.
void prosesHapus(listPesanan &daftar, stackUndo &riwayat) {
    int id = 0;
    if (!bacaIdValid("ID pesanan yang dihapus : ", id)) {
        return;
    }
    addressPesanan P = Nil;
    if (!deleteByID(daftar, id, P)) {
        cout << "Pesanan dengan ID " << id << " tidak ditemukan." << endl;
        return;
    }
    // salin data ke stack dulu sebelum node P dibebaskan dari memori
    AksiUndo catatan = {AKSI_HAPUS, P->info};
    push(riwayat, alokasiUndo(catatan));
    dealokasiPesanan(P);
    cout << "Pesanan berhasil dihapus." << endl;
}

// Mencari satu pesanan lewat ID lalu menampilkan ringkasannya.
void cariDenganId(listPesanan daftar) {
    int id = 0;
    if (!bacaIdValid("Masukkan ID : ", id)) {
        return;
    }
    addressPesanan P = findByID(daftar, id);
    if (P == Nil) {
        cout << "Pesanan dengan ID " << id << " tidak ditemukan." << endl;
        return;
    }
    tampilRingkasPesanan(P->info);
}

// Submenu pencarian pesanan berdasarkan ID, nama, atau status.
void prosesCari(listPesanan daftar) {
    cout << "\n--- Cari Pesanan ---" << endl;
    cout << "1. Berdasarkan ID" << endl;
    cout << "2. Berdasarkan nama" << endl;
    cout << "3. Berdasarkan status" << endl;
    cout << "0. Kembali" << endl;
    int pilihan = 0;
    if (!bacaAngkaRentang("Pilihan : ", MENU_MIN, MENU_CARI_MAX, pilihan) || pilihan == 0) {
        return;
    }
    if (pilihan == 1) {
        cariDenganId(daftar);
    } else if (pilihan == 2) {
        string kataKunci;
        if (bacaTeksWajib("Masukkan nama : ", kataKunci)) {
            findByNama(daftar, kataKunci);
        }
    } else if (pilihan == 3) {
        string status;
        if (bacaStatusCari(status)) {
            findByStatus(daftar, status);
        }
    }
}

// Menampilkan pilihan submenu kelola pesanan.
void cetakMenuPesanan() {
    cout << "\n--- Kelola Pesanan ---" << endl;
    cout << "1. Tambah pesanan" << endl;
    cout << "2. Lihat pesanan (maju)" << endl;
    cout << "3. Lihat pesanan (mundur)" << endl;
    cout << "4. Edit pesanan" << endl;
    cout << "5. Hapus pesanan" << endl;
    cout << "6. Cari pesanan" << endl;
    cout << "0. Kembali" << endl;
}

// Menjalankan submenu pengelolaan data pesanan.
void menuKelolaPesanan(listPesanan &daftar, antrian &antrianCucian, stackUndo &riwayat) {
    int pilihan = -1;
    while (pilihan != 0 && !cin.eof()) {
        cetakMenuPesanan();
        if (!bacaAngkaRentang("Pilihan : ", MENU_MIN, MENU_PESANAN_MAX, pilihan)) {
            return;
        }
        if (pilihan == 1) {
            prosesTambah(daftar, antrianCucian, riwayat);
        } else if (pilihan == 2) {
            printInfo(daftar);
        } else if (pilihan == 3) {
            printInfoMundur(daftar);
        } else if (pilihan == 4) {
            prosesEdit(daftar, antrianCucian, riwayat);
        } else if (pilihan == 5) {
            prosesHapus(daftar, riwayat);
        } else if (pilihan == 6) {
            prosesCari(daftar);
        }
    }
}

// Memasukkan salinan pesanan yang sudah ada di daftar ke antrian cucian.
void prosesMasukAntrian(listPesanan daftar, antrian &antrianCucian) {
    int id = 0;
    if (!bacaIdValid("ID pesanan masuk antrian : ", id)) {
        return;
    }
    addressPesanan P = findByID(daftar, id);
    if (P == Nil) {
        cout << "Pesanan dengan ID " << id << " tidak ditemukan." << endl;
        return;
    }
    if (P->info.status == STATUS_SELESAI || adaDiAntrian(antrianCucian, id)) {
        cout << "Pesanan sudah selesai atau sudah ada di antrian." << endl;
        return;
    }
    insert(antrianCucian, alokasiAntrian(P->info));
    cout << "Pesanan ID " << id << " berhasil dimasukkan ke antrian." << endl;
}

// Memproses antrian terdepan dan menyinkronkan status Selesai ke daftar pesanan.
void prosesLayaniAntrian(listPesanan &daftar, antrian &antrianCucian) {
    Pesanan hasil;
    if (!prosesAntrian(antrianCucian, hasil)) {
        cout << "Antrian kosong." << endl;
        return;
    }
    addressPesanan P = findByID(daftar, hasil.id);
    if (P == Nil) {
        cout << "Pesanan ID " << hasil.id << " sudah dihapus dari daftar pesanan." << endl;
        return;
    }
    updateStatus(P, STATUS_SELESAI);
    cout << "Pesanan selesai diproses:" << endl;
    tampilRingkasPesanan(P->info);
}

// Menampilkan isi antrian beserta jumlah pesanan yang menunggu.
void tampilAntrian(antrian antrianCucian) {
    printInfo(antrianCucian);
    cout << "Jumlah pesanan dalam antrian : " << nbList(antrianCucian) << endl;
}

// Menjalankan submenu antrian cucian.
void menuAntrian(listPesanan &daftar, antrian &antrianCucian) {
    int pilihan = -1;
    while (pilihan != 0 && !cin.eof()) {
        cout << "\n--- Antrian Cucian ---" << endl;
        cout << "1. Masukkan pesanan ke antrian" << endl;
        cout << "2. Proses antrian terdepan" << endl;
        cout << "3. Tampilkan antrian" << endl;
        cout << "0. Kembali" << endl;
        if (!bacaAngkaRentang("Pilihan : ", MENU_MIN, MENU_ANTRIAN_MAX, pilihan)) {
            return;
        }
        if (pilihan == 1) {
            prosesMasukAntrian(daftar, antrianCucian);
        } else if (pilihan == 2) {
            prosesLayaniAntrian(daftar, antrianCucian);
        } else if (pilihan == 3) {
            tampilAntrian(antrianCucian);
        }
    }
}

// Mengembalikan satu catatan aksi hapus atau edit ke daftar pesanan.
void pulihkanAksiUndo(listPesanan &daftar, antrian &antrianCucian, const AksiUndo &aksi) {
    if (aksi.jenis == AKSI_HAPUS) {
        if (!tambahPesanan(daftar, aksi.data)) {
            cout << "Undo gagal: ID " << aksi.data.id << " sudah dipakai lagi." << endl;
        } else {
            cout << "Undo hapus berhasil: pesanan ID " << aksi.data.id << " dikembalikan." << endl;
        }
    } else if (aksi.jenis == AKSI_EDIT) {
        addressPesanan P = findByID(daftar, aksi.data.id);
        if (P == Nil) {
            cout << "Undo edit gagal: pesanan ID " << aksi.data.id << " sudah tidak ada." << endl;
        } else {
            updateElm(P, aksi.data.nama, aksi.data.berat, aksi.data.paket);
            sinkronkanAntrian(antrianCucian, P->info);
            cout << "Undo edit berhasil: pesanan ID " << aksi.data.id << " dikembalikan." << endl;
        }
    }
}

// Menampilkan riwayat undo lalu membatalkan aksi paling baru di stack.
void prosesUndo(listPesanan &daftar, antrian &antrianCucian, stackUndo &riwayat) {
    cout << "\n--- Riwayat Undo ---" << endl;
    viewStack(riwayat);
    addressUndo P = pop(riwayat);
    if (P == Nil) {
        cout << "Tidak ada aksi." << endl;
        return;
    }
    pulihkanAksiUndo(daftar, antrianCucian, P->info);
    dealokasiUndo(P);
}

// Menampilkan daftar pilihan menu utama.
void cetakMenuUtama() {
    cout << "\n--- Sistem Manajemen Laundry Kiloan ---" << endl;
    cout << "1. Kelola pesanan" << endl;
    cout << "2. Antrian cucian" << endl;
    cout << "3. Undo hapus/edit terakhir" << endl;
    cout << "4. Statistik" << endl;
    cout << "0. Keluar" << endl;
}

// Menjalankan loop menu utama sampai user memilih keluar atau input habis.
void jalankanMenuUtama(listPesanan &daftar, antrian &antrianCucian, stackUndo &riwayatUndo) {
    int pilihan = -1;
    while (pilihan != 0 && !cin.eof()) {
        cetakMenuUtama();
        if (!bacaAngkaRentang("Pilihan : ", MENU_MIN, MENU_UTAMA_MAX, pilihan)) {
            return;
        }
        if (pilihan == 1) {
            menuKelolaPesanan(daftar, antrianCucian, riwayatUndo);
        } else if (pilihan == 2) {
            menuAntrian(daftar, antrianCucian);
        } else if (pilihan == 3) {
            prosesUndo(daftar, antrianCucian, riwayatUndo);
        } else if (pilihan == 4) {
            tampilStatistik(daftar);
        }
    }
}

// Inisialisasi semua struktur data, jalankan menu utama, lalu bebaskan memori.
int main() {
    listPesanan daftar;
    antrian antrianCucian;
    stackUndo riwayatUndo;
    createList(daftar);
    createQueue(antrianCucian);
    createStack(riwayatUndo);

    jalankanMenuUtama(daftar, antrianCucian, riwayatUndo);

    deleteAll(daftar);
    delAll(antrianCucian);
    delAllStack(riwayatUndo);
    cout << "Terima kasih telah menggunakan program ini." << endl;
    return 0;
}
