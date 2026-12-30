# Esports Tournament Management

Tugas Besar Struktur Data menggunakan Multi Linked List (MLL) dengan bahasa C++ berbasis Command Line Interface (CLI).

## 1. Parent List (ListTurnamen)

Linked List utama yang menyimpan data turnamen.

Atribut:

- nama: Nama turnamen
- game: Jenis game
- prizePool: Total hadiah turnamen

Pointer:

- next: Menunjuk ke turnamen berikutnya
- firstChild: Menunjuk ke pertandingan pertama

## 2. Child List (Pertandingan)

Linked List turunan yang menyimpan pertandingan milik setiap turnamen.

Atribut:

- idMatch: ID unik pertandingan
- timA: Nama tim pertama
- timB: Nama tim kedua
- skor: Hasil pertandingan
- status: Status pertandingan

Pointer:

- next: Menunjuk ke pertandingan berikutnya

## 3. Relasi dan Aturan Bisnis

- Satu turnamen dapat memiliki nol atau lebih pertandingan.
- Setiap pertandingan dimiliki oleh satu turnamen.
- Parent terhubung melalui pointer next, sedangkan child terhubung melalui pointer next dari firstChild milik parent.
- Jika turnamen belum memiliki pertandingan, firstChild bernilai nullptr.
- Nama turnamen dan ID pertandingan harus unik.
- Menghapus turnamen juga menghapus seluruh pertandingan miliknya.
- Status pertandingan terdiri dari Belum Main, Berlangsung, dan Selesai.
- Prize pool tidak boleh bernilai negatif.
- Seluruh memori dibersihkan ketika program keluar.

## 4. Fitur Program

### Kelola Turnamen

- Tambah turnamen
- Cari turnamen berdasarkan nama
- Edit nama, game, dan prize pool
- Hapus turnamen beserta seluruh pertandingannya
- Tampilkan daftar turnamen

### Kelola Pertandingan

- Tambah pertandingan
- Cari pertandingan berdasarkan ID di seluruh turnamen
- Edit ID pertandingan, nama tim, skor, dan status
- Update skor dan status secara langsung
- Hapus pertandingan
- Tampilkan pertandingan dalam satu turnamen
- Filter pertandingan berdasarkan status

### Tampilkan Seluruh Data

Menampilkan semua turnamen beserta daftar pertandingan yang dimiliki oleh setiap turnamen.

### Statistik Turnamen

- Rekapitulasi pertandingan berdasarkan status
- Hitung jumlah pertandingan pada satu turnamen
- Hitung jumlah seluruh pertandingan
- Hitung total prize pool
- Cari turnamen dengan prize pool terbesar
- Cari turnamen dengan pertandingan terbanyak

## 5. Struktur Menu

```text
===== ESPORTS TOURNAMENT MANAGEMENT =====
1. Kelola turnamen
2. Kelola pertandingan
3. Tampilkan seluruh data
4. Statistik turnamen
0. Keluar
```

Setiap menu memiliki submenu sesuai dengan operasi yang tersedia. Pengelompokan menu dilakukan agar program lebih sederhana dan mudah digunakan.

## 6. Struktur File

- main.cpp: Program utama dan antarmuka menu CLI
- turnamen.h: Definisi tipe data, struktur ADT, dan deklarasi fungsi
- turnamen.cpp: Implementasi operasi Multi Linked List
- README.md: Dokumentasi proyek

## 7. Cara Menjalankan

Clone repository:

```bash
git clone https://github.com/aquilapanggabean/tubess-STD.git
cd tubess-STD
```

Kompilasi program menggunakan G++:

```bash
g++ main.cpp turnamen.cpp -o tubess.exe
```

Jalankan program melalui PowerShell:

```powershell
.\tubess.exe
```

Program memuat tiga turnamen dan enam pertandingan sebagai data awal. Seluruh data disimpan dalam memori selama program berjalan.

## 8. Versi Website

Selain versi CLI, proyek ini juga menyediakan versi website bernama **CIRCUIT** sebagai pengembangan tambahan dengan antarmuka interaktif untuk pengelolaan turnamen eSports dan visualisasi struktur data Multi Linked List.

**Akses website:**

[CIRCUIT - Esports Tournament Management](https://circuit-weld.vercel.app/)

Versi website dikembangkan untuk memudahkan penggunaan, visualisasi, dan demonstrasi konsep Multi Linked List.

