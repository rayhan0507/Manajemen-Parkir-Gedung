#include <iostream>
#include "header/area-parkir.h"
using namespace std;

int main()
{
    listParkir L;
    createListParkir(L);

    int jumlahAreaParkir = 0;
    cout << "Jumlah area parkir: ";
    cin >> jumlahAreaParkir;
    if (jumlahAreaParkir <= 0) return 0;

    for (int i = 0; i < jumlahAreaParkir; i++) {
        int kodeArea, lantai, kapasitasSlot;
        string jenisKendaraan;
        cout << "Kode area: ";
        cin >> kodeArea;
        cout << "Lantai: ";
        cin >> lantai;
        cout << "Jenis kendaraan: ";
        cin >> jenisKendaraan;
        cout << "Kapasitas slot: ";
        cin >> kapasitasSlot;
        insertLastParkir(L, allocateParkir(kodeArea, lantai, jenisKendaraan, kapasitasSlot));
    }

    displayParent(L);
    return 0;
}
