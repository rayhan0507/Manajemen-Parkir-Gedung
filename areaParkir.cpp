#include <iostream>
#include "header/area-parkir.h"
#include "header/kendaraan.h"

using namespace std;

void createListParkir(listParkir &L) {
    L.first = nullptr;
    L.last = nullptr;
}

adrParkir allocateParkir(int kodeArea, int lantai , string jenisKendaraan,int nomorTiket, int tarif) {
    adrParkir P = new areaParkir;
    P->info.kodeArea = kodeArea;
    P->info.lantai = lantai;
    P->info.jenisKendaraan = jenisKendaraan;
    P->info.nomorTiket = nomorTiket;
    P->info.tarif = tarif;
    P->info.riwayatTerisi = 0;
    P->info.currentUse = false;
    P->next = nullptr;
    P->prev = nullptr;
    P->firstKendaraan = nullptr;
    return P;
}

void displayParent(listParkir L) {
    adrParkir Q = L.first;
    while (Q != nullptr) {
        cout << "kode area: " << Q->info.kodeArea << endl;
        cout << "lantai: " << Q->info.lantai << endl;
        cout << "jenis kendaraan: " Q->info.jenisKendaraan << endl;
        cout << "nomor tiket: " << Q->info.nomorTiket << endl;
        cout << "tarif: " << Q->info.tarif << endl;
        cout << (Q->next != nullptr ? ", " : "");
    }
}

adrParkir searchParkir(listParkir L, int kodeArea) {
    // pakai binary search tree
}

adrParkir findArea(adrParkir P, string platNomor) {
    // pakai binary search tree
}

int jumlahAreaTerisi(listParkir &L) {
    adrParkir = Q;
    int total = 0;
    while (Q != nullptr) {
        if (Q->info.currentUse == true) {
            total++;
        }
    }
    return total;
}       total++;
        }
    }
    return total;
}