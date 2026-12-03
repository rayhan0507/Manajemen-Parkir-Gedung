#include "header/area-parkir.h"

void createListParkir(listParkir &L) {
    L.first = nullptr;
    L.last = nullptr;
}

adrParkir allocateParkir(int kodeArea, int lantai, string jenisKendaraan, int kapasitasSlot) {
    adrParkir P = new areaParkir;
    P->info.kodeArea = kodeArea;
    P->info.lantai = lantai;
    P->info.jenisKendaraan = jenisKendaraan;
    P->info.kapasitasSlot = kapasitasSlot;
    P->next = nullptr;
    P->prev = nullptr;
    createListKendaraan(P->kendaraan);
    return P;
}

void insertLastParkir(listParkir &L, adrParkir P) {
    if (P == nullptr) return;
    if (L.first == nullptr) {
        L.first = P;
        L.last = P;
    } else {
        P->prev = L.last;
        L.last->next = P;
        L.last = P;
    }
}

int jumlahKendaraanArea(adrParkir P) {
    int total = 0;
    if (P == nullptr) return 0;
    for (adrKendaraan K = P->kendaraan.first; K != nullptr; K = K->next) {
        total++;
    }
    return total;
}

void displayParent(listParkir L) {
    for (adrParkir Q = L.first; Q != nullptr; Q = Q->next) {
        cout << "kode area: " << Q->info.kodeArea << endl;
        cout << "lantai: " << Q->info.lantai << endl;
        cout << "jenis kendaraan: " << Q->info.jenisKendaraan << endl;
        cout << "kapasitas slot: " << Q->info.kapasitasSlot << endl;
        cout << "kendaraan terisi: " << jumlahKendaraanArea(Q) << endl;
    }
}

adrParkir searchParkir(listParkir L, int kodeArea) {
    for (adrParkir Q = L.first; Q != nullptr; Q = Q->next) {
        if (Q->info.kodeArea == kodeArea) return Q;
    }
    return nullptr;
}

int sisaSlotArea(adrParkir P) {
    if (P == nullptr) return 0;
    int sisa = P->info.kapasitasSlot - jumlahKendaraanArea(P);
    return sisa < 0 ? 0 : sisa;
}

adrParkir areaPalingTerisi(listParkir L) {
    adrParkir hasil = nullptr;
    int maks = 0;
    for (adrParkir Q = L.first; Q != nullptr; Q = Q->next) {
        int isi = jumlahKendaraanArea(Q);
        if (hasil == nullptr || isi > maks) {
            maks = isi;
            hasil = Q;
        }
    }
    return hasil;
}

int jumlahAreaTerisi(listParkir L) {
    int total = 0;
    for (adrParkir Q = L.first; Q != nullptr; Q = Q->next) {
        if (Q->kendaraan.first != nullptr) total++;
    }
    return total;
}

bool insertKendaraanToArea(adrParkir &P, adrKendaraan K) {
    if (P == nullptr || K == nullptr) return false;
    if (jumlahKendaraanArea(P) >= P->info.kapasitasSlot) return false;
    insertLastKendaraan(P->kendaraan, K);
    return true;
}

bool deleteKendaraanFromArea(adrParkir &P, adrKendaraan &K) {
    if (P == nullptr || K == nullptr) return false;

    if (K->prev != nullptr) {
        K->prev->next = K->next;
    } else {
        P->kendaraan.first = K->next;
    }
    if (K->next != nullptr) {
        K->next->prev = K->prev;
    } else {
        P->kendaraan.last = K->prev;
    }
    K->next = nullptr;
    K->prev = nullptr;
    return true;
}

adrKendaraan findKendaraanInArea(adrParkir P, string platNomor) {
    if (P == nullptr) return nullptr;
    return findKendaraan(P->kendaraan, platNomor);
}
