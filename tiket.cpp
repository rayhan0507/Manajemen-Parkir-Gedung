#include "header/tiket.h"

adrTiket allocateTiket(int nomorTiket, string platNomor, int kodeArea, int jamMasuk) {
    adrTiket P = new tiket;
    P->nomorTiket = nomorTiket;
    P->platNomor = platNomor;
    P->kodeArea = kodeArea;
    P->jamMasuk = jamMasuk;
    P->jamKeluar = -1;
    P->tarif = 0;
    P->left = nullptr;
    P->right = nullptr;
    return P;
}

void insertTiket(adrTiket &root, adrTiket P) {
    if (P == nullptr) return;
    if (root == nullptr) {
        root = P;
    } else if (P->nomorTiket < root->nomorTiket) {
        insertTiket(root->left, P);
    } else if (P->nomorTiket > root->nomorTiket) {
        insertTiket(root->right, P);
    } else {
        delete P;
    }
}

adrTiket searchTiket(adrTiket root, int nomorTiket) {
    while (root != nullptr) {
        if (nomorTiket == root->nomorTiket) return root;
        root = nomorTiket < root->nomorTiket ? root->left : root->right;
    }
    return nullptr;
}

double totalPendapatanTiket(adrTiket root) {
    if (root == nullptr) return 0;
    return root->tarif + totalPendapatanTiket(root->left) + totalPendapatanTiket(root->right);
}
