#include <iostream>
#include <limits>
#include <cstdlib>
#include "header/area-parkir.h"
#include "header/tiket.h"

using namespace std;

int bacaInt() {
    int x;
    cin >> x;
    while (!cin) {
        if(cin.eof()) {
            exit(0);
        }
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Input harus berupa angka. Coba lagi: ";
        cin >> x;
    }
    return x;
}

int main()
{
    listParkir L;
    createListParkir(L);

    adrTiket root = nullptr;
    int nomorTiketBerikut = 1;
    int pilihan = -1;
    
    while (pilihan != 0) {
        cout << "\n===== MENU MANAJEMEN PARKIR =====" << endl;
        cout << "1. Tambah area parkir" << endl;
        cout << "2. Hapus area parkir" << endl;
        cout << "3. Tampilkan data" << endl;
        cout << "4. Cari area" << endl;
        cout << "5. Kendaraan masuk" << endl;
        cout << "6. Kendaraan keluar" << endl;
        cout << "7. Hapus kendaraan dan tiket" << endl;
        cout << "8. Cek relasi area dan kendaraan" << endl;
        cout << "9. Jumlah parent dari kendaraan" << endl;
        cout << "10. Cari tiket" << endl;
        cout << "11. Tampilkan tiket BST" << endl;
        cout << "12. Statistik tiket BST" << endl;
        cout << "13. Area dengan okupansi tertinggi" << endl;
        cout << "14. Pendapatan rentang nomor tiket" << endl;
        cout << "15. Total pendapatan" << endl;
        cout << "0. Keluar" << endl;
        cout << "Pilihan: ";
        pilihan = bacaInt();

        if (pilihan == 0) {
            cout << "Keluar dari program." << endl;
        } else if (pilihan == 1) {
            int kodeArea = 0, lantai = 0, kapasitasSlot = 0;
            string jenisKendaraan;

            cout << "Kode area: ";
            kodeArea = bacaInt();
            cout << "Lantai: ";
            lantai = bacaInt();
            cout << "Jenis kendaraan (Motor/Mobil): ";
            cin >> jenisKendaraan;
            cout << "Kapasitas slot: ";
            kapasitasSlot = bacaInt();

            if (searchParkir(L, kodeArea) != nullptr) {
                cout << "Kode area sudah dipakai." << endl;
            } else if (kapasitasSlot <= 0) {
                cout << "Kapasitas slot harus lebih dari 0." << endl;
            } else {
                insertFirstParkir(L, allocateParkir(kodeArea, lantai, jenisKendaraan, kapasitasSlot));
                cout << "Area berhasil ditambahkan." << endl;
            }
        } else if (pilihan == 2) {
            int kodeArea = 0;

            cout << "Kode area yang dihapus: ";
            kodeArea = bacaInt();

            if (searchParkir(L, kodeArea) == nullptr) {
                cout << "Area tidak ditemukan." << endl;
            } else {
                deleteParkir(L, kodeArea);
                cout << "Area beserta kendaraannya dihapus. Tiket lama tetap ada di BST." << endl;
            }
        } else if (pilihan == 3) {
            int jenisTampilan = 0;

            cout << "1. Parent beserta child" << endl;
            cout << "2. Child beserta parent" << endl;
            cout << "Pilih tampilan: ";
            jenisTampilan = bacaInt();

            if (jenisTampilan == 1) {
                displayParent(L);
            } else if (jenisTampilan == 2) {
                displayKendaraanDenganParent(L);
            } else {
                cout << "Pilihan tampilan tidak valid." << endl;
            }
        } else if (pilihan == 4) {
            int kodeArea = 0;

            cout << "Kode area yang dicari: ";
            kodeArea = bacaInt();

            adrParkir P = searchParkir(L, kodeArea);

            if (P == nullptr) {
                cout << "Area tidak ditemukan." << endl;
            } else {
                cout << "Kode area   : " << P->info.kodeArea << endl;
                cout << "Lantai      : " << P->info.lantai << endl;
                cout << "Jenis       : " << P->info.jenisKendaraan << endl;
                cout << "Kapasitas   : " << P->info.kapasitasSlot << endl;
                cout << "Terisi      : " << jumlahKendaraanArea(P) << endl;
                cout << "Sisa slot   : " << sisaSlotArea(P) << endl;
            }
        } else if (pilihan == 5) {
            int kodeArea = 0, jamMasuk = 0;
            string platNomor, jenisKendaraan;

            cout << "Kode area: ";
            kodeArea = bacaInt();
            cout << "Plat nomor: ";
            cin >> platNomor;
            cout << "Jenis kendaraan: ";
            cin >> jenisKendaraan;
            cout << "Jam masuk (HHMM, contoh 0930): ";
            jamMasuk = bacaInt();

            adrParkir P = searchParkir(L, kodeArea);

            if (P == nullptr) {
                cout << "Area tidak ditemukan." << endl;
            } else if (jamMasuk < 0 || jamMasuk / 100 >= 24 || jamMasuk % 100 >= 60) {
                cout << "Jam masuk tidak valid." << endl;
            } else if (jenisKendaraan != P->info.jenisKendaraan) {
                cout << "Jenis kendaraan tidak sesuai. Area ini untuk " << P->info.jenisKendaraan << "." << endl;
            } else if (sisaSlotArea(P) <= 0) {
                cout << "Slot area penuh." << endl;
            } else {
                infoKendaraan data;
                data.platNomor = platNomor;
                data.jenisKendaraan = jenisKendaraan;
                data.jamMasuk = jamMasuk;
                data.nomorTiket = nomorTiketBerikut;

                adrKendaraan K = allocateKendaraan(data);
                insertKendaraanToArea(P, K);

                adrTiket T = allocateTiket(nomorTiketBerikut, platNomor, kodeArea, jamMasuk);
                insertTiket(root, T);

                cout << "Kendaraan masuk. Nomor tiket: " << nomorTiketBerikut << endl;
                nomorTiketBerikut++;
            }
        } else if (pilihan == 6) {
            int nomorTiket = 0, jamKeluar = 0;

            cout << "Nomor tiket: ";
            nomorTiket = bacaInt();
            cout << "Jam keluar (HHMM, contoh 1030): ";
            jamKeluar = bacaInt();

            adrTiket T = searchTiket(root, nomorTiket);

            if (T == nullptr) {
                cout << "Tiket tidak ditemukan." << endl;
            } else if (T->jamKeluar != -1) {
                cout << "Tiket ini sudah tercatat keluar." << endl;
            } else if (jamKeluar < 0 || jamKeluar / 100 >= 24 || jamKeluar % 100 >= 60) {
                cout << "Jam keluar tidak valid." << endl;
            } else {
                int menitMasuk = (T->jamMasuk / 100) * 60 + (T->jamMasuk % 100);
                int menitKeluar = (jamKeluar / 100) * 60 + (jamKeluar % 100);

                if (menitKeluar < menitMasuk) {
                    cout << "Jam keluar lebih awal dari jam masuk." << endl;
                } else {
                    int lamaMenit = menitKeluar - menitMasuk;
                    int lamaJam = lamaMenit / 60;
                    if (lamaMenit % 60 != 0) {
                        lamaJam++;
                    }
                    if (lamaJam < 1) {
                        lamaJam = 1;
                    }

                    adrParkir P = searchParkir(L, T->kodeArea);
                    int tarifPerJam = 3000;
                    if (P != nullptr) {
                        if (P->info.jenisKendaraan == "Motor") {
                            tarifPerJam = 2000;
                        } else if (P->info.jenisKendaraan == "Mobil") {
                            tarifPerJam = 5000;
                        }
                    }

                    T->jamKeluar = jamKeluar;
                    T->tarif = lamaJam * tarifPerJam;

                    if (P != nullptr) {
                        adrKendaraan K = findKendaraanInArea(P, T->platNomor);
                        if (K != nullptr) {
                            deleteKendaraanFromArea(P, K);
                            delete K;
                        } else {
                            cout << "Peringatan: kendaraan tidak ditemukan di area." << endl;
                        }
                    } else {
                        cout << "Peringatan: area tiket sudah dihapus." << endl;
                    }

                    cout << "Lama parkir : " << lamaJam << " jam" << endl;
                    cout << "Tarif       : " << T->tarif << endl;
                }
            }
        } else if (pilihan == 7) {
            int kodeArea = 0;
            string platNomor;

            cout << "Kode area: ";
            kodeArea = bacaInt();
            cout << "Plat nomor: ";
            cin >> platNomor;

            adrParkir P = searchParkir(L, kodeArea);

            if (P == nullptr) {
                cout << "Area tidak ditemukan." << endl;
            } else {
                adrKendaraan K = findKendaraanInArea(P, platNomor);
                if (K == nullptr) {
                    cout << "Kendaraan tidak ada di area ini." << endl;
                } else {
                    int nomorTiket = K->info.nomorTiket;
                    deleteKendaraanFromArea(P, K);
                    delete K;
                    deleteTiket(root, nomorTiket);
                    cout << "Kendaraan dan tiket " << nomorTiket << " dihapus. Pendapatan tiket ikut hilang." << endl;
                }
            }
        } else if (pilihan == 8) {
            int kodeArea = 0;
            string platNomor;

            cout << "Kode area: ";
            kodeArea = bacaInt();
            cout << "Plat nomor: ";
            cin >> platNomor;

            adrParkir P = searchParkir(L, kodeArea);

            if (P == nullptr) {
                cout << "Area tidak ditemukan." << endl;
            } else {
                adrKendaraan K = findKendaraanInArea(P, platNomor);
                if (K == nullptr) {
                    cout << "Tidak berelasi: kendaraan tidak ada di area ini." << endl;
                } else if (isKendaraanInArea(P, K)) {
                    cout << "Berelasi: kendaraan adalah child area ini." << endl;
                } else {
                    cout << "Tidak berelasi." << endl;
                }
            }
        } else if (pilihan == 9) {
            string platNomor;
            adrKendaraan K = nullptr;
            adrParkir P;

            cout << "Plat nomor kendaraan: ";
            cin >> platNomor;

            P = L.first;
            while (P != nullptr && K == nullptr) {
                K = findKendaraanInArea(P, platNomor);
                P = P->next;
            }

            if (K == nullptr) {
                cout << "Kendaraan tidak ditemukan di area mana pun." << endl;
            } else {
                cout << "Jumlah parent kendaraan: " << jumlahParentKendaraan(L, K) << endl;
            }
        } else if (pilihan == 10) {
            int nomorTiket = 0;

            cout << "Nomor tiket: ";
            nomorTiket = bacaInt();

            adrTiket T = searchTiket(root, nomorTiket);

            if (T == nullptr) {
                cout << "Tiket tidak ditemukan." << endl;
            } else {
                adrParkir P = searchParkir(L, T->kodeArea);
                adrKendaraan K = nullptr;

                cout << "Nomor tiket : " << T->nomorTiket << endl;
                cout << "Plat nomor  : " << T->platNomor << endl;
                cout << "Kode area   : " << T->kodeArea << endl;
                cout << "Jam masuk   : " << T->jamMasuk << endl;
                if (T->jamKeluar == -1) {
                    cout << "Jam Keluar  : Belum Keluar" << endl;
                } else {
                    cout << "Jam keluar  : " << T->jamKeluar << endl;
                }
                cout << "Tarif       : " << T->tarif << endl;

                if (P == nullptr) {
                    cout << "Lokasi      : area sudah dihapus" << endl;
                } else {
                    cout << "Lokasi      : kode " << P->info.kodeArea << ", lantai " << P->info.lantai << endl;
                    K = findKendaraanInArea(P, T->platNomor);
                }

                if (T->jamKeluar >= 0) {
                    cout << "Status      : sudah keluar" << endl;
                } else if (K != nullptr) {
                    cout << "Status      : masih parkir" << endl;
                } else {
                    cout << "Status      : tiket aktif, kendaraan tidak ditemukan" << endl;
                }
            }
        } else if (pilihan == 11) {
            int jenisTraversal = 0;

            cout << "1. In-order" << endl;
            cout << "2. Pre-order" << endl;
            cout << "3. Post-order" << endl;
            cout << "Pilih traversal: ";
            jenisTraversal = bacaInt();
            if (root == nullptr) {
                cout << "BST tiket masih kosong." << endl;
            } else if (jenisTraversal == 1) {
                inOrderTiket(root);
            } else if (jenisTraversal == 2) {
                preOrderTiket(root);
            } else if (jenisTraversal == 3) {
                postOrderTiket(root);
            } else {
                cout << "Pilihan traversal tidak valid." << endl;
            }
        } else if (pilihan == 12) {
            if (root == nullptr) {
                cout << "BST tiket masih kosong." << endl;
            } else {
                adrTiket minimum = minTiket(root);
                adrTiket maksimum = maxTiket(root);

                cout << "Tiket minimum : " << minimum->nomorTiket << endl;
                cout << "Tiket maksimum: " << maksimum->nomorTiket << endl;
                cout << "Tinggi pohon  : " << tinggiTiket(root) << endl;
                cout << "Jumlah node   : " << jumlahTiket(root) << endl;
            }
        } else if (pilihan == 13) {
            adrParkir P = areaPalingTerisi(L);

            if (P == nullptr) {
                cout << "Belum ada area parkir." << endl;
            } else {
                int isi = jumlahKendaraanArea(P);

                cout << "Kode area   : " << P->info.kodeArea << endl;
                cout << "Lantai      : " << P->info.lantai << endl;
                cout << "Jenis       : " << P->info.jenisKendaraan << endl;
                cout << "Terisi      : " << isi << " dari " << P->info.kapasitasSlot << " slot" << endl;

                if (P->info.kapasitasSlot > 0) {
                    cout << "Okupansi    : " << (isi * 100) / P->info.kapasitasSlot << "%" << endl;
                }
            }
        } else if (pilihan == 14) {
            int dari = 0, sampai = 0;

            cout << "Dari nomor tiket: ";
            dari = bacaInt();
            cout << "Sampai nomor tiket: ";
            sampai = bacaInt();

            if (dari > sampai) {
                cout << "Rentang tidak valid." << endl;
            } else {
                cout << "Total pendapatan: " << totalPendapatanRentang(root, dari, sampai) << endl;
            }
        } else if (pilihan == 15) {
            cout << "Total pendapatan seluruh tiket: " << totalPendapatanTiket(root) << endl;
        }
    }

    return 0;
}
