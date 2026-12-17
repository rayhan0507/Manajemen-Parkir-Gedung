# 🅿️ Manajemen Parkir Gedung

<div align="center">

### 🚗 Smart Parking Management System

**Tugas Besar Struktur Data — Kelompok Bersiaplah**

[![C++](https://img.shields.io/badge/C++-17-00599C?style=for-the-badge&logo=cplusplus)](https://isocpp.org/)
[![Data Structure](https://img.shields.io/badge/Data_Structure-MLL%20%7C%20BST-8A2BE2?style=for-the-badge)](#-data-structure)
[![Status](https://img.shields.io/badge/Status-Completed-brightgreen?style=for-the-badge)](#-development-progress)

*Mengelola parkir lebih terstruktur dengan implementasi Multi Linked List dan Binary Search Tree.*

</div>

---
<div align="center"> 
    <img src="assets/banner.svg" alt="manajemen parking gedung" width="100%">
</div>


## 📖 About The Project

**Manajemen Parkir Gedung** merupakan proyek Tugas Besar Struktur Data yang dikembangkan oleh kelompok **Bersiaplah IF-49-11**.

Aplikasi CLI berbasis C++ ini dirancang untuk mengelola area parkir dalam gedung, pencatatan kendaraan masuk dan keluar, pengecekan relasi area–kendaraan, serta pengelolaan tiket dan perhitungan tarif parkir menggunakan struktur data **Multi Linked List (MLL)** dan **Binary Search Tree (BST)**.

### 🎯 Project Objectives

- Mengelola beberapa area parkir dalam satu gedung menggunakan Doubly Linked List sebagai parent.
- Mencatat kendaraan yang sedang parkir sebagai child pada masing-masing area parkir.
- Menyimpan dan mencari riwayat tiket parkir menggunakan Binary Search Tree berdasarkan `nomorTiket`.
- Menghitung durasi parkir, tarif otomatis berdasarkan jenis kendaraan, okupansi area, serta total pendapatan.

## 🧩 Data Structure

Project ini menggunakan dua struktur data utama:

### 1. Multi Linked List (MLL 1-to-N)

Menggunakan relasi **One-to-Many (1-N)** dengan implementasi **Doubly Linked List** pada parent (`listParkir` / `areaParkir`) maupun child (`listKendaraan` / `kendaraan`), di mana satu area parkir dapat menampung banyak kendaraan sesuai kapasitas dan jenis kendaraannya.

#### Parent — `parkir` (`header/area-parkir.h`)
| Field | Type | Description |
| :--- | :--- | :--- |
| `kodeArea` | `int` | **Primary Identifier**. Kode unik area parkir |
| `lantai` | `int` | Lokasi lantai area parkir |
| `jenisKendaraan` | `string` | Jenis kendaraan yang diperbolehkan (`Motor` / `Mobil`) |
| `kapasitasSlot` | `int` | Kapasitas maksimum slot kendaraan pada area |

#### Child — `infoKendaraan` (`header/kendaraan.h`)
| Field | Type | Description |
| :--- | :--- | :--- |
| `platNomor` | `string` | Identitas plat nomor kendaraan |
| `jenisKendaraan` | `string` | Jenis kendaraan (`Motor` / `Mobil`) |
| `jamMasuk` | `int` | Waktu kendaraan masuk dalam format `HHMM` (contoh: `0930`) |
| `nomorTiket` | `int` | Nomor tiket yang terhubung ke node tiket di BST |

### 2. Binary Search Tree (BST)

Digunakan untuk menyimpan dan mencari data tiket parkir berdasarkan `nomorTiket` sebagai key (`header/tiket.h`). Nomor tiket duplikat ditolak saat penyisipan.

#### Node — `tiket` (`header/tiket.h`)
| Field | Type | Description |
| :--- | :--- | :--- |
| `nomorTiket` | `int` | **BST Key**. Identitas unik tiket (otomatis mulai dari `1`) |
| `platNomor` | `string` | Plat nomor kendaraan |
| `kodeArea` | `int` | Kode area tempat kendaraan parkir |
| `jamMasuk` | `int` | Waktu masuk dalam format `HHMM` |
| `jamKeluar` | `int` | Waktu keluar dalam format `HHMM` (`-1` jika masih parkir) |
| `tarif` | `double` | Total biaya parkir |

## ⚙️ Main Features & Menu

Program menyediakan 15 menu interaktif di `main.cpp`:

| No | Menu | Description |
| :--- | :--- | :--- |
| `1` | Tambah area parkir | Menambah node area baru ke awal list dengan validasi `kodeArea` unik dan `kapasitasSlot > 0` |
| `2` | Hapus area parkir | Menghapus area beserta seluruh child kendaraannya (tiket lama tetap tersimpan di BST) |
| `3` | Tampilkan data | Menampilkan daftar **Parent beserta Child** atau **Child beserta Parent** |
| `4` | Cari area | Mencari area berdasarkan `kodeArea` dan menampilkan detail kapasitas, terisi, serta sisa slot |
| `5` | Kendaraan masuk | Memvalidasi area, format jam `HHMM`, kesesuaian jenis kendaraan, dan sisa slot; membuat node kendaraan di MLL dan tiket di BST |
| `6` | Kendaraan keluar | Memvalidasi jam keluar, menghitung durasi (pembulatan ke atas per jam, min. 1 jam) dan tarif, memperbarui tiket BST, serta melepas kendaraan dari area |
| `7` | Hapus kendaraan dan tiket | Menghapus node kendaraan dari area sekaligus menghapus node tiketnya dari BST |
| `8` | Cek relasi area dan kendaraan | Mengecek apakah suatu kendaraan berelasi sebagai child dari area tertentu |
| `9` | Jumlah parent dari kendaraan | Menghitung jumlah parent yang memiliki node kendaraan terkait |
| `10` | Cari tiket | Mencari tiket di BST berdasarkan `nomorTiket` beserta status parkir dan lokasi area |
| `11` | Tampilkan tiket BST | Menampilkan seluruh tiket dengan traversal **In-order**, **Pre-order**, atau **Post-order** |
| `12` | Statistik tiket BST | Menampilkan nomor tiket minimum, maksimum, tinggi pohon (`tinggiTiket`), dan jumlah node (`jumlahTiket`) |
| `13` | Area dengan okupansi tertinggi | Menampilkan area dengan jumlah kendaraan terbanyak beserta persentase okupansinya |
| `14` | Pendapatan rentang nomor tiket | Menghitung total tarif tiket pada rentang `dari` hingga `sampai` nomor tiket |
| `15` | Total pendapatan | Menghitung akumulasi `tarif` seluruh tiket yang tersimpan di BST |

### 💰 Skema Tarif Parkir
Perhitungan tarif pada menu **Kendaraan keluar**:
- **Motor**: `Rp 2.000 / jam`
- **Mobil**: `Rp 5.000 / jam`
- **Jenis lainnya**: `Rp 3.000 / jam`
- Durasi parkir dihitung dari selisih menit `jamKeluar - jamMasuk` dan dibulatkan ke atas per jam (minimal `1` jam).

## 📈 Development Progress

| Component | Progress |
| :--- | :--- |
| Repository & Project Configuration | ✅ Completed |
| Header Organization (`area-parkir.h`, `kendaraan.h`, `tiket.h`) | ✅ Completed |
| Multi Linked List (`areaParkir.cpp`, `kendaraan.cpp`) | ✅ Completed |
| Binary Search Tree (`tiket.cpp`) | ✅ Completed |
| Main Program & System Integration (`main.cpp`) | ✅ Completed |

## 🛠️ Tech Stack

| Technology | Purpose |
| :--- | :--- |
| C++17 | Main Programming Language |
| GCC / Code::Blocks / Xcode | Compilation & Development |
| Git | Version Control |
| GitHub | Repository & Collaboration |

## 🚀 Getting Started

Clone repository:

```bash
git clone https://github.com/rayhan0507/Manajemen-Parkir-Gedung.git
cd Manajemen-Parkir-Gedung
```

Compile menggunakan GCC:

```bash
g++ -std=c++17 main.cpp areaParkir.cpp kendaraan.cpp tiket.cpp -o parkir
```

Run:

```bash
./parkir
```

## 📂 Project Structure

```text
Manajemen-Parkir-Gedung/
│
├── assets/
│   └── banner.svg
├── header/
│   ├── area-parkir.h
│   ├── kendaraan.h
│   └── tiket.h
├── Manajemen Parkir Gedung.xcodeproj/
├── .gitignore
├── Manajemen-Parkir-Gedung.cbp
├── areaParkir.cpp
├── kendaraan.cpp
├── main.cpp
├── README.md
└── tiket.cpp
```

## 👥 Authors

**Team Bersiaplah — IF-49-11**

- [ryxageneral](https://github.com/rayhan0507)
- [mulki](https://github.com/muhammadmulkir)
- [cici](https://github.com/andireskiramadhanii)


## 🔗 Links

[![GitHub](https://img.shields.io/badge/GitHub-Repository-181717?style=for-the-badge&logo=github)](https://github.com/rayhan0507/Manajemen-Parkir-Gedung)
[![Portfolio](https://img.shields.io/badge/Portfolio-000000?style=for-the-badge&logo=ko-fi&logoColor=white)](YOUR_PORTFOLIO_LINK)
[![LinkedIn](https://img.shields.io/badge/LinkedIn-0A66C2?style=for-the-badge&logo=linkedin&logoColor=white)](YOUR_LINKEDIN_LINK)
[![Instagram](https://img.shields.io/badge/Instagram-E4405F?style=for-the-badge&logo=instagram&logoColor=white)](YOUR_INSTAGRAM_LINK)

---

<div align="center">

**Made with ❤️ by Team Bersiaplah**

*Organize. Connect. Park.*

</div>
