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

adrTiket allocateTiket(int nomorTiket, string platNomor, int kodeArea, int jamMasuk);
void insertTiket(adrTiket &root, adrTiket P);
adrTiket searchTiket(adrTiket root, int nomorTiket);
double totalPendapatanTiket(adrTiket root);

#endif
