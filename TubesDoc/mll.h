#ifndef MLL_H_INCLUDED
#define MLL_H_INCLUDED

#include <string>
using namespace std;

struct Dokumen;
struct Kategori;
struct Relasi;

typedef Dokumen*  adrDokumen;
typedef Kategori* adrKategori;
typedef Relasi*   adrRelasi;

// ---------- Node Relasi ----------
struct Relasi {
    adrKategori toChild;   // kategori yang dituju
    adrRelasi   next;      // relasi berikutnya
};

// ---------- Node Parent (Dokumen) ----------
struct Dokumen {
    string      idDokumen;
    string      judul;
    int         tahun;
    adrDokumen  next;
    adrDokumen  prev;
    adrRelasi   relasi;    // awal list relasi milik dokumen
};

// ---------- Node Child (Kategori) ----------
struct Kategori {
    string      idKategori;
    string      namaKategori;
    adrKategori next;
};

struct ListParent { adrDokumen  first, last; };
struct ListChild  { adrKategori first; };

int bandingId(const string &a, const string &b);

// ============ PARENT (Dokumen) ============
void        createParent(ListParent &L);
adrDokumen  alokasiParent(string id, string judul, int tahun);
void        insertParent(ListParent &L, adrDokumen P);          // insert last
void        deleteFirstParent(ListParent &L, adrDokumen &P);
void        deleteLastParent(ListParent &L, adrDokumen &P);
void        deleteAfterParent(ListParent &L, adrDokumen Prec, adrDokumen &P);
bool        deleteParent(ListParent &L, string id);             // hapus dokumen + relasinya
adrDokumen  findParent(const ListParent &L, string id);
void        printParent(const ListParent &L);

// ============ CHILD (Kategori) ============
void        createChild(ListChild &L);
adrKategori alokasiChild(string id, string nama);
void        insertChild(ListChild &L, adrKategori C);           // insert first
void        deleteFirstChild(ListChild &L, adrKategori &C);
void        deleteLastChild(ListChild &L, adrKategori &C);
void        deleteAfterChild(ListChild &L, adrKategori Prec, adrKategori &C);
bool        deleteChild(ListChild &LC, ListParent &LP, string id); // hapus kategori + semua relasi yg menunjuk
adrKategori findChild(const ListChild &L, string id);
void        printChild(const ListChild &L);

// ============ RELASI ============
void        createRelasi(adrDokumen D);                         // relasi = NULL
adrRelasi   alokasiRelasi(adrKategori C);
void        insertFirstRelasi(adrDokumen D, adrRelasi R);
void        insertAfterRelasi(adrRelasi Prec, adrRelasi R);
bool        insertRelasi(adrDokumen D, adrKategori C);          // insert after, urut ID, tolak ganda
void        deleteFirstRelasi(adrDokumen D, adrRelasi &R);
void        deleteLastRelasi(adrDokumen D, adrRelasi &R);
void        deleteAfterRelasi(adrRelasi Prec, adrRelasi &R);
bool        deleteRelasi(adrDokumen D, adrKategori C);          // hapus 1 relasi dokumen-kategori
adrRelasi   findRelasi(adrDokumen D, adrKategori C);            // cek relasi ganda
void        hapusRelasiKategori(ListParent &LP, adrKategori C); // sapu relasi ke kategori C
void        hapusSemuaRelasi(adrDokumen D);

// ============ FUNGSI KASUS ============
int         countRelasi(adrDokumen D);
void        hapusSemua(ListParent &LP, ListChild &LC);               // bebaskan seluruh memori
void        printAll(const ListParent &LP);                          // (f)
void        printDokumenByKategori(const ListParent &LP,
                                   const ListChild &LC, string idK); // (g)
void        printKategoriByDokumen(const ListParent &LP, string idD);// (h)
void        printTerbanyakTersedikit(const ListParent &LP);          // (i)

#endif // MLL_H_INCLUDED
