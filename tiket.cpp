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

void deleteTiket(adrTiket &root, int nomorTiket) {
    if (root == nullptr) {
        return;
    }
    if (nomorTiket < root->nomorTiket) {
        deleteTiket(root->left, nomorTiket);
    } else if (nomorTiket > root->nomorTiket) {
        deleteTiket(root->right, nomorTiket);
    } else {
        if (root->left == nullptr && root->right == nullptr) {
            delete root;
            root = nullptr;
        } else if (root->left == nullptr) {
            adrTiket hapus = root;
            root = root->right;
            delete hapus;
        } else if (root->right == nullptr) {
            adrTiket hapus = root;
            root = root->left;
            delete hapus;
        } else {
            adrTiket ganti = root->right;
            while (ganti->left != nullptr) {
                ganti = ganti->left;
            }
            root->nomorTiket = ganti->nomorTiket;
            root->platNomor = ganti->platNomor;
            root->kodeArea = ganti->kodeArea;
            root->jamMasuk = ganti->jamMasuk;
            root->jamKeluar = ganti->jamKeluar;
            root->tarif = ganti->tarif;
            deleteTiket(root->right, ganti->nomorTiket);
        }
    }
}

void inOrderTiket(adrTiket root) {
    if (root == nullptr) {
        return;
    }
    inOrderTiket(root->left);
    cout << "No. Tiket  : " << root->nomorTiket << endl;
    cout << "Plat Nomor : " << root->platNomor << endl;
    cout << "Kode Area  : " << root->kodeArea << endl;
    cout << "Jam Masuk  : " << root->jamMasuk << endl;
    cout << "Jam Keluar : " << root->jamKeluar << endl;
    cout << "Tarif      : " << root->tarif << endl;
    cout << "------------------------" << endl;
    inOrderTiket(root->right);
}

void preOrderTiket(adrTiket root) {
    if (root == nullptr) {
        return;
    }
    cout << "No. Tiket  : " << root->nomorTiket << endl;
    cout << "Plat Nomor : " << root->platNomor << endl;
    cout << "Kode Area  : " << root->kodeArea << endl;
    cout << "Jam Masuk  : " << root->jamMasuk << endl;
    cout << "Jam Keluar : " << root->jamKeluar << endl;
    cout << "Tarif      : " << root->tarif << endl;
    cout << "------------------------" << endl;
    preOrderTiket(root->left);
    preOrderTiket(root->right);
}

void postOrderTiket(adrTiket root) {
    if (root == nullptr) {
        return;
    }
    postOrderTiket(root->left);
    postOrderTiket(root->right);
    cout << "No. Tiket  : " << root->nomorTiket << endl;
    cout << "Plat Nomor : " << root->platNomor << endl;
    cout << "Kode Area  : " << root->kodeArea << endl;
    cout << "Jam Masuk  : " << root->jamMasuk << endl;
    cout << "Jam Keluar : " << root->jamKeluar << endl;
    cout << "Tarif      : " << root->tarif << endl;
    cout << "------------------------" << endl;
}

adrTiket minTiket(adrTiket root) {
    if (root == nullptr) {
        return nullptr;
    }
    while (root->left != nullptr) {
        root = root->left;
    }
    return root;
}

adrTiket maxTiket(adrTiket root) {
    if (root == nullptr) {
        return nullptr;
    }
    while (root->right != nullptr) {
        root = root->right;
    }
    return root;
}

int tinggiTiket(adrTiket root) {
    if (root == nullptr) {
        return 0;
    }
    int kiri = tinggiTiket(root->left);
    int kanan = tinggiTiket(root->right);
    if (kiri > kanan) {
        return kiri + 1;
    } else {
        return kanan + 1;
    }
}

int jumlahTiket(adrTiket root) {
    if (root == nullptr) {
        return 0;
    }
    return 1 + jumlahTiket(root->left) + jumlahTiket(root->right);
}

double totalPendapatanTiket(adrTiket root) {
    if (root == nullptr) return 0;
    return root->tarif + totalPendapatanTiket(root->left) + totalPendapatanTiket(root->right);
}

double totalPendapatanRentang(adrTiket root, int dari, int sampai) {
    if (root == nullptr) {
        return 0;
    }
    double total = 0;
    if (root->nomorTiket >= dari && root->nomorTiket <= sampai) {
        total = root->tarif;
    }
    return total + totalPendapatanRentang(root->left, dari, sampai)
                 + totalPendapatanRentang(root->right, dari, sampai);
}
