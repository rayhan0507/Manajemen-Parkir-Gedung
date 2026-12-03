#include <iostream>
#include "header/area-parkir.h"
#include "header/kendaraan.h"

using namespace std;

// I.S. : L belum terdefinisi
// F.S. : L kosong, first dan last bernilai NULL
void createListParkir(listParkir &L) {
    L.first = nullptr;
    L.last = nullptr;
}

// I.S. : data area sudah terisi
// F.S. : node area baru dialokasikan dengan list kendaraan kosong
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

// I.S. : L mungkin kosong, P adalah node area
// F.S. : P ditambahkan di awal list
void insertFirstParkir(listParkir &L, adrParkir P) {
    if (L.first == nullptr) {
        L.first = P;
        L.last = P;
    } else {
        P->next = L.first;
        L.first->prev = P;
        L.first = P;
    }
}

// I.S. : L mungkin kosong, P adalah node area
// F.S. : P ditambahkan di akhir list
void insertLastParkir(listParkir &L, adrParkir P) {
    if (L.first == nullptr) {
        L.first = P;
        L.last = P;
    } else {
        P->prev = L.last;
        L.last->next = P;
        L.last = P;
    }
}

// I.S. : L mungkin kosong, kodeArea adalah kunci area
// F.S. : area dengan kodeArea dihapus beserta seluruh child-nya
void deleteParkir(listParkir &L, int kodeArea) {
    adrParkir P = searchParkir(L, kodeArea);
    adrKendaraan K;
    if (P != nullptr) {
        while (P->kendaraan.first != nullptr) {
            deleteFirstKendaraan(P->kendaraan, K);
            delete K;
        }
        if (P == L.first) {
            L.first = P->next;
        } else {
            P->prev->next = P->next;
        }
        if (P == L.last) {
            L.last = P->prev;
        } else {
            P->next->prev = P->prev;
        }
        delete P;
    }
}

// I.S. : L mungkin kosong
// F.S. : seluruh parent beserta child-nya ditampilkan
void displayParent(listParkir L) {
    adrParkir Q = L.first;
    while (Q != nullptr) {
        cout << "kode area: " << Q->info.kodeArea << endl;
        cout << "lantai: " << Q->info.lantai << endl;
        cout << "jenis kendaraan: " << Q->info.jenisKendaraan << endl;
        cout << "kapasitas slot: " << Q->info.kapasitasSlot << endl;
        cout << "jumlah kendaraan: " << jumlahKendaraanArea(Q) << endl;
        showKendaraan(Q->kendaraan);
        Q = Q->next;
    }
}

// I.S. : L mungkin kosong
// F.S. : seluruh child ditampilkan beserta parent-nya
void displayKendaraanDenganParent(listParkir L) {
    adrParkir Q = L.first;
    adrKendaraan K;
    while (Q != nullptr) {
        K = Q->kendaraan.first;
        while (K != nullptr) {
            cout << "Plat Nomor : " << K->info.platNomor << endl;
            cout << "Jenis      : " << K->info.jenisKendaraan << endl;
            cout << "Jam Masuk  : " << K->info.jamMasuk << endl;
            cout << "No. Tiket  : " << K->info.nomorTiket << endl;
            cout << "Kode Area  : " << Q->info.kodeArea << endl;
            cout << "Lantai     : " << Q->info.lantai << endl;
            cout << "------------------------" << endl;
            K = K->next;
        }
        Q = Q->next;
    }
}

// I.S. : L mungkin kosong
// F.S. : mengembalikan alamat area dengan kodeArea, atau NULL
adrParkir searchParkir(listParkir L, int kodeArea) {
    adrParkir Q = L.first;
    adrParkir hasil = nullptr;
    while (Q != nullptr && hasil == nullptr) {
        if (Q->info.kodeArea == kodeArea) {
            hasil = Q;
        }
        Q = Q->next;
    }
    return hasil;
}

// I.S. : P adalah area yang valid
// F.S. : mengembalikan jumlah child pada P
int jumlahKendaraanArea(adrParkir P) {
    int total = 0;
    adrKendaraan K;
    if (P != nullptr) {
        K = P->kendaraan.first;
        while (K != nullptr) {
            total++;
            K = K->next;
        }
    }
    return total;
}

// I.S. : L mungkin kosong, K adalah node kendaraan
// F.S. : mengembalikan 1 jika K punya parent di L, 0 jika tidak
int jumlahParentKendaraan(listParkir L, adrKendaraan K) {
    int total = 0;
    adrParkir Q = L.first;
    adrKendaraan C;
    while (Q != nullptr) {
        C = Q->kendaraan.first;
        while (C != nullptr) {
            if (C == K) {
                total++;
            }
            C = C->next;
        }
        Q = Q->next;
    }
    return total;
}

// I.S. : P adalah area yang valid
// F.S. : mengembalikan sisa slot P
int sisaSlotArea(adrParkir P) {
    int sisa = 0;
    if (P != nullptr) {
        sisa = P->info.kapasitasSlot - jumlahKendaraanArea(P);
        if (sisa < 0) {
            sisa = 0;
        }
    }
    return sisa;
}

// I.S. : L mungkin kosong
// F.S. : mengembalikan area dengan child terbanyak
adrParkir areaPalingTerisi(listParkir L) {
    adrParkir Q = L.first;
    adrParkir hasil = nullptr;
    int maks = 0;
    int isi;
    while (Q != nullptr) {
        isi = jumlahKendaraanArea(Q);
        if (hasil == nullptr || isi > maks) {
            maks = isi;
            hasil = Q;
        }
        Q = Q->next;
    }
    return hasil;
}

// I.S. : L mungkin kosong
// F.S. : mengembalikan jumlah area yang memiliki child
int jumlahAreaTerisi(listParkir L) {
    int total = 0;
    adrParkir Q = L.first;
    while (Q != nullptr) {
        if (jumlahKendaraanArea(Q) > 0) {
            total++;
        }
        Q = Q->next;
    }
    return total;
}

// I.S. : P adalah area valid, K adalah node kendaraan
// F.S. : K ditambahkan menjadi child P jika jenis dan slot sesuai
void insertKendaraanToArea(adrParkir &P, adrKendaraan K) {
    if (P != nullptr && K != nullptr) {
        if (K->info.jenisKendaraan == P->info.jenisKendaraan) {
            if (jumlahKendaraanArea(P) < P->info.kapasitasSlot) {
                insertLastKendaraan(P->kendaraan, K);
            }
        }
    }
}

// I.S. : P dan K valid serta saling berelasi
// F.S. : K dilepas dari child P tanpa menghapus parent
void deleteKendaraanFromArea(adrParkir &P, adrKendaraan &K) {
    if (P != nullptr && K != nullptr) {
        if (isKendaraanInArea(P, K)) {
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
        }
    }
}

// I.S. : P adalah area valid
// F.S. : mengembalikan child dengan platNomor, atau NULL
adrKendaraan findKendaraanInArea(adrParkir P, string platNomor) {
    adrKendaraan K;
    adrKendaraan hasil = nullptr;
    if (P != nullptr) {
        K = P->kendaraan.first;
        while (K != nullptr && hasil == nullptr) {
            if (K->info.platNomor == platNomor) {
                hasil = K;
            }
            K = K->next;
        }
    }
    return hasil;
}

// I.S. : P dan K valid
// F.S. : mengembalikan true jika K adalah child P
bool isKendaraanInArea(adrParkir P, adrKendaraan K) {
    adrKendaraan C;
    bool hasil = false;
    if (P != nullptr) {
        C = P->kendaraan.first;
        while (C != nullptr && hasil == false) {
            if (C == K) {
                hasil = true;
            }
            C = C->next;
        }
    }
    return hasil;
}
