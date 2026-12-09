# Tubes Struktur Data: Data Dokumen (Multi Linked List Model 2)

Tugas Besar mata kuliah **Struktur Data**, Program Studi Teknologi Informasi, Telkom University Surabaya.
Studi kasus no. 2: **Data Dokumen**. Program C++ yang mengelola dokumen dan kategori dengan hubungan **banyak ke banyak (N-M)** memakai **Multi Linked List Model 2** dan konsep ADT.

## Deskripsi

Satu dokumen dapat masuk ke banyak kategori, dan satu kategori dapat dimiliki banyak dokumen. Hubungan ini dimodelkan dengan tiga list:

| List | Jenis | Metode insert | Isi node |
|---|---|---|---|
| Dokumen (parent) | Double linked list | Insert last | ID, judul, tahun, `next`, `prev`, `relasi` |
| Kategori (child) | Single linked list | Insert first | ID, nama, `next` |
| Relasi (satu list per dokumen) | Single linked list | Insert after (terurut ID kategori) | pointer `toChild`, `next` |

Setiap node relasi hanya menunjuk ke node kategori, tanpa menyalin data, sehingga data kategori hanya tersimpan satu kali. Penghapusan selalu dimulai dari relasi, baru node dokumen atau kategorinya, supaya tidak ada pointer menggantung.

## Fitur

| Menu | Fungsi |
|---|---|
| 1 | (a) Tambah dokumen |
| 2 | (b) Tambah kategori |
| 3 | (c) Hubungkan dokumen dan kategori (relasi ganda ditolak) |
| 4 | (d) Hapus dokumen beserta relasinya |
| 5 | (e) Hapus kategori beserta semua relasi yang menunjuk kepadanya |
| 6 | (f) Tampilkan semua dokumen beserta kategorinya |
| 7 | (g) Tampilkan dokumen dari kategori tertentu |
| 8 | (h) Tampilkan kategori dari dokumen tertentu |
| 9 | (i) Dokumen dengan kategori terbanyak dan tersedikit |
| 10 | Hapus relasi dokumen dan kategori |
| 11 | Tampilkan daftar dokumen dan kategori |
| 12 | Muat data contoh (D1 sampai D6, K1 sampai K5) |
| 0 | Keluar |

ID tidak sensitif huruf besar-kecil (`d1` dibaca sebagai `D1`).

## Struktur File

```
.
├── mll.h      # deklarasi ADT (struct dan prototype fungsi)
├── mll.cpp    # implementasi list parent, child, relasi, dan fungsi kasus
├── main.cpp   # menu dan alur program
└── README.md
```

## Cara Menjalankan

**Dengan g++:**

```bash
g++ -std=c++11 main.cpp mll.cpp -o dokumen
./dokumen        # Windows: dokumen.exe
```

**Dengan Code::Blocks:** buat project Console Application C++, tambahkan `mll.h`, `mll.cpp`, dan `main.cpp`, lalu Build and Run.

## Contoh Data dan Keluaran

Pilih menu **12** untuk memuat data contoh, lalu menu **6**:

```
DATA SELURUH DOKUMEN:
  [D1] Modul C++ (2024)
      -> [K1] Informatika
      -> [K4] Pendidikan
  [D2] Pola hidup (2023)
      -> [K2] Kesehatan
      -> [K4] Pendidikan
  [D3] Jurnal AI (2025)
      -> [K1] Informatika
      -> [K2] Kesehatan
      -> [K5] Sains
  [D4] Startup (2022)
      -> [K1] Informatika
      -> [K3] Bisnis
  [D5] Wirausaha (2021)
      -> [K3] Bisnis
      -> [K4] Pendidikan
  [D6] Kimia (2024)
      -> [K5] Sains
```

Menu **9** menampilkan **D3** sebagai dokumen dengan kategori terbanyak (3) dan **D6** sebagai yang tersedikit (1).

Kategori di bawah tiap dokumen selalu terurut menurut ID kategori. List kategori sendiri berurutan terbalik (K5 sampai K1) karena memakai insert first.

## Anggota Kelompok

| Nama | NIM |
|---|---|
| An Nafi Juta Jack Vucend | 108092500001 |
| Abdullah Syiraj Afif Khasan Al-Wahab | 108092500033 |
| Khaizan Insya Alkhadira Pohan | 108092500045 |

Dosen pengampu: Yohanes Setiawan [YOH]

## Catatan

Proyek ini dibuat untuk keperluan akademik (Tugas Besar Struktur Data, TA 2026/2027).
