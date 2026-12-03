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

void createListParkir(listParkir &L);
adrParkir allocateParkir(int kodeArea, int lantai, string jenisKendaraan, int kapasitasSlot);
void insertLastParkir(listParkir &L, adrParkir P);
void displayParent(listParkir L);
adrParkir searchParkir(listParkir L, int kodeArea);
int jumlahKendaraanArea(adrParkir P);
int sisaSlotArea(adrParkir P);
adrParkir areaPalingTerisi(listParkir L);
int jumlahAreaTerisi(listParkir L);

bool insertKendaraanToArea(adrParkir &P, adrKendaraan K);
bool deleteKendaraanFromArea(adrParkir &P, adrKendaraan &K);
adrKendaraan findKendaraanInArea(adrParkir P, string platNomor);

#endif
