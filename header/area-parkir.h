#ifndef AREA_PARKIR_H
#define AREA_PARKIR_H

#include <iostream>
#include <string>
#include "kendaraan.h"
using namespace std;
typedef struct areaParkir *adrParkir;

struct parkir {
    int kodeArea;
    int lantai;
    string jenisKendaraan;
    int kapasitasSlot;
};

struct areaParkir {
    parkir info;
    adrParkir next;
    adrParkir prev;
    listKendaraan kendaraan;
};

struct listParkir {
    adrParkir first;
    adrParkir last;
};

// I.S. : L belum terdefinisi
// F.S. : L kosong, first dan last bernilai NULL
void createListParkir(listParkir &L);

// I.S. : data area sudah terisi
// F.S. : node area baru dialokasikan dengan list kendaraan kosong
adrParkir allocateParkir(int kodeArea, int lantai, string jenisKendaraan, int kapasitasSlot);

// I.S. : L mungkin kosong, P adalah node area
// F.S. : P ditambahkan di awal list
void insertFirstParkir(listParkir &L, adrParkir P);

// I.S. : L mungkin kosong, P adalah node area
// F.S. : P ditambahkan di akhir list
void insertLastParkir(listParkir &L, adrParkir P);

// I.S. : L mungkin kosong, kodeArea adalah kunci area
// F.S. : area dengan kodeArea dihapus beserta seluruh child-nya
void deleteParkir(listParkir &L, int kodeArea);

// I.S. : L mungkin kosong
// F.S. : seluruh parent beserta child-nya ditampilkan
void displayParent(listParkir L);

// I.S. : L mungkin kosong
// F.S. : seluruh child ditampilkan beserta parent-nya
void displayKendaraanDenganParent(listParkir L);

// I.S. : L mungkin kosong
// F.S. : mengembalikan alamat area dengan kodeArea, atau NULL
adrParkir searchParkir(listParkir L, int kodeArea);

// I.S. : P adalah area yang valid
// F.S. : mengembalikan jumlah child pada P
int jumlahKendaraanArea(adrParkir P);

// I.S. : L mungkin kosong, K adalah node kendaraan
// F.S. : mengembalikan 1 jika K punya parent di L, 0 jika tidak
int jumlahParentKendaraan(listParkir L, adrKendaraan K);

// I.S. : P adalah area yang valid
// F.S. : mengembalikan sisa slot P
int sisaSlotArea(adrParkir P);

// I.S. : L mungkin kosong
// F.S. : mengembalikan area dengan child terbanyak
adrParkir areaPalingTerisi(listParkir L);

// I.S. : L mungkin kosong
// F.S. : mengembalikan jumlah area yang memiliki child
int jumlahAreaTerisi(listParkir L);

// I.S. : P adalah area valid, K adalah node kendaraan
// F.S. : K ditambahkan menjadi child P jika slot masih tersedia
void insertKendaraanToArea(adrParkir &P, adrKendaraan K);

// I.S. : P dan K valid serta saling berelasi
// F.S. : K dilepas dari child P tanpa menghapus parent
void deleteKendaraanFromArea(adrParkir &P, adrKendaraan &K);

// I.S. : P adalah area valid
// F.S. : mengembalikan child dengan platNomor, atau NULL
adrKendaraan findKendaraanInArea(adrParkir P, string platNomor);

// I.S. : P dan K valid
// F.S. : mengembalikan true jika K adalah child P
bool isKendaraanInArea(adrParkir P, adrKendaraan K);

#endif
