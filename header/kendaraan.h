#ifndef KENDARAAN_H
#define KENDARAAN_H

#include <iostream>
#include <string>

using namespace std;

typedef struct kendaraan *adrKendaraan;

struct infoKendaraan {
    string platNomor;
    string jenisKendaraan;
    int jamMasuk;
    int nomorTiket;
};

struct kendaraan {
    infoKendaraan info;
    adrKendaraan next;
    adrKendaraan prev;
};

struct listKendaraan {
    adrKendaraan first;
    adrKendaraan last;
};

// I.S. : L belum terdefinisi
// F.S. : L kosong, first dan last bernilai NULL
void createListKendaraan(listKendaraan &L);

// I.S. : data kendaraan sudah terisi
// F.S. : node kendaraan baru dialokasikan
adrKendaraan allocateKendaraan(infoKendaraan data);

// I.S. : L mungkin kosong, p adalah node kendaraan
// F.S. : p ditambahkan di awal list
void insertFirstKendaraan(listKendaraan &L, adrKendaraan p);

// I.S. : L mungkin kosong, p adalah node kendaraan
// F.S. : p ditambahkan di akhir list
void insertLastKendaraan(listKendaraan &L, adrKendaraan p);

// I.S. : L mungkin kosong
// F.S. : node pertama dilepas dari L, p berisi node tersebut
void deleteFirstKendaraan(listKendaraan &L, adrKendaraan &p);

// I.S. : L mungkin kosong
// F.S. : node terakhir dilepas dari L, p berisi node tersebut
void deleteLastKendaraan(listKendaraan &L, adrKendaraan &p);

// I.S. : prec adalah node di dalam L
// F.S. : node setelah prec dilepas dari L, p berisi node tersebut
void deleteAfterKendaraan(listKendaraan &L, adrKendaraan prec, adrKendaraan &p);

// I.S. : L mungkin kosong
// F.S. : mengembalikan node dengan platNomor, atau NULL
adrKendaraan findKendaraan(listKendaraan L, string platNomor);

// I.S. : L mungkin kosong
// F.S. : seluruh data kendaraan pada L ditampilkan
void showKendaraan(listKendaraan L);

#endif
