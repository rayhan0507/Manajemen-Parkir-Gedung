#ifndef TIKET_H
#define TIKET_H

#include <iostream>
#include <string>
using namespace std;

typedef struct tiket *adrTiket;

struct tiket {
    int nomorTiket;
    string platNomor;
    int kodeArea;
    int jamMasuk;
    int jamKeluar;
    double tarif;
    adrTiket left;
    adrTiket right;
};

// Nomor tiket yang sama ditolak, tidak dimasukkan ke BST.

// I.S. : data tiket sudah terisi
// F.S. : node tiket baru dialokasikan
adrTiket allocateTiket(int nomorTiket, string platNomor, int kodeArea, int jamMasuk);

// I.S. : root mungkin kosong, P adalah node tiket
// F.S. : P dimasukkan ke BST sesuai nomorTiket, duplikat ditolak
void insertTiket(adrTiket &root, adrTiket P);

// I.S. : root mungkin kosong
// F.S. : mengembalikan node dengan nomorTiket, atau NULL
adrTiket searchTiket(adrTiket root, int nomorTiket);

// I.S. : root mungkin kosong
// F.S. : node dengan nomorTiket dihapus tanpa merusak aturan BST
void deleteTiket(adrTiket &root, int nomorTiket);

// I.S. : root mungkin kosong
// F.S. : seluruh tiket ditampilkan urut nomor tiket
void inOrderTiket(adrTiket root);

// I.S. : root mungkin kosong
// F.S. : seluruh tiket ditampilkan pre-order
void preOrderTiket(adrTiket root);

// I.S. : root mungkin kosong
// F.S. : seluruh tiket ditampilkan post-order
void postOrderTiket(adrTiket root);

// I.S. : root mungkin kosong
// F.S. : mengembalikan node dengan nomor tiket terkecil, atau NULL
adrTiket minTiket(adrTiket root);

// I.S. : root mungkin kosong
// F.S. : mengembalikan node dengan nomor tiket terbesar, atau NULL
adrTiket maxTiket(adrTiket root);

// I.S. : root mungkin kosong
// F.S. : mengembalikan tinggi BST
int tinggiTiket(adrTiket root);

// I.S. : root mungkin kosong
// F.S. : mengembalikan jumlah node BST
int jumlahTiket(adrTiket root);

// I.S. : root mungkin kosong
// F.S. : mengembalikan total tarif seluruh tiket
double totalPendapatanTiket(adrTiket root);

// I.S. : root mungkin kosong, dari <= sampai
// F.S. : mengembalikan total tarif tiket pada rentang nomor tiket
double totalPendapatanRentang(adrTiket root, int dari, int sampai);

#endif
