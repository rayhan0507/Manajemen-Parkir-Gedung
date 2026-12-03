#include <cassert>
#include <iostream>
#include "header/kendaraan.h"
#include "header/area-parkir.h"
#include "header/tiket.h"
using namespace std;

int main() {
    // Vehicle list
    listKendaraan V;
    createListKendaraan(V);
    infoKendaraan d1 = {"B1", "Mobil", 8, 1};
    infoKendaraan d2 = {"B2", "Mobil", 9, 2};
    adrKendaraan K3 = allocateKendaraan(d1);
    adrKendaraan K4 = allocateKendaraan(d2);
    insertLastKendaraan(V, K3);
    insertLastKendaraan(V, K4);
    assert(V.first == K3 && V.last == K4);
    assert(findKendaraan(V, "B2") == K4);

    // Area holds its own child list and respects capacity
    adrParkir A = allocateParkir(1, 1, "Mobil", 1);
    adrKendaraan K1 = allocateKendaraan(d1);
    adrKendaraan K2 = allocateKendaraan(d2);
    assert(insertKendaraanToArea(A, K1));
    assert(!insertKendaraanToArea(A, K2));
    assert(jumlahKendaraanArea(A) == 1);
    assert(sisaSlotArea(A) == 0);
    assert(findKendaraanInArea(A, "B1") == K1);
    assert(deleteKendaraanFromArea(A, K1));
    assert(jumlahKendaraanArea(A) == 0 && K1->next == nullptr);

    // BST tickets
    adrTiket root = nullptr;
    adrTiket T2 = allocateTiket(20, "B2", 1, 9);
    adrTiket T1 = allocateTiket(10, "B1", 1, 8);
    T1->tarif = 5000;
    T2->tarif = 7000;
    insertTiket(root, T2);
    insertTiket(root, T1);
    assert(searchTiket(root, 10) == T1);
    assert(searchTiket(root, 99) == nullptr);
    assert(totalPendapatanTiket(root) == 12000);
    assert(root->nomorTiket == 20 && root->left == T1);

    cout << "Semua test lulus" << endl;
    return 0;
}
