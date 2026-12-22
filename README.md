# tubes-STD

# Esports Tournament Management

Tugas Besar Struktur Data menggunakan Multi Linked List (MLL) dengan bahasa C++.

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

- Satu turnamen dapat memiliki banyak pertandingan, dan setiap pertandingan dimiliki oleh satu turnamen.
- Parent terhubung melalui pointer next, sedangkan child terhubung melalui pointer next dari firstChild milik parent.
- Jika turnamen belum memiliki pertandingan, firstChild bernilai nullptr.
- ID pertandingan dipastikan tidak ada duplikasi di seluruh turnamen.
- Menghapus turnamen juga menghapus seluruh pertandingan milik turnamen tersebut.
- Memori seluruh turnamen dan pertandingan dibersihkan saat program keluar.

## 4. Fitur Program

- Tambah turnamen dengan nama, jenis game, dan prize pool.
- Tambah pertandingan pada turnamen tertentu beserta ID, dua tim, skor, dan status.
- Cari turnamen beserta daftar pertandingannya.
- Cari pertandingan berdasarkan ID di seluruh turnamen.
- Perbarui skor dan status pertandingan.
- Filter pertandingan berdasarkan status: Belum Main, Berlangsung, atau Selesai.
- Hapus pertandingan berdasarkan ID dalam satu turnamen.
- Hapus turnamen beserta seluruh pertandingan miliknya.
- Tampilkan daftar turnamen.
- Tampilkan seluruh pertandingan dalam satu turnamen.
- Tampilkan seluruh turnamen beserta pertandingannya.
- Tampilkan statistik: jumlah pertandingan per turnamen berdasarkan status, total prize pool, prize pool terbesar, dan turnamen dengan pertandingan terbanyak.
- Memuat data awal sebagai contoh saat program dijalankan.
- Validasi input menu dan prize pool.

## 5. Struktur File dan Kompilasi

- main.cpp: Program utama dan antarmuka menu CLI
- turnamen.h: Deklarasi tipe data struct dan prototipe fungsi
- turnamen.cpp: Implementasi operasi Multi Linked List
- README.md: Dokumentasi proyek

Perintah kompilasi:

```bash
g++ main.cpp turnamen.cpp -o tubes
```
