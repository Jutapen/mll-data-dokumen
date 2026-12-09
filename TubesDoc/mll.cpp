#include "mll.h"
#include <iostream>
using namespace std;

int bandingId(const string &a, const string &b) {
    if (a.size() != b.size()) return (a.size() < b.size()) ? -1 : 1;
    if (a == b) return 0;
    return (a < b) ? -1 : 1;
}


void createParent(ListParent &L) {
    L.first = NULL;
    L.last  = NULL;
}

adrDokumen alokasiParent(string id, string judul, int tahun) {
    adrDokumen P = new Dokumen;
    P->idDokumen = id;
    P->judul     = judul;
    P->tahun     = tahun;
    P->next      = NULL;
    P->prev      = NULL;
    createRelasi(P);
    return P;
}

void insertParent(ListParent &L, adrDokumen P) {
    if (L.first == NULL) {
        L.first = P;
        L.last  = P;
    } else {
        P->prev       = L.last;
        L.last->next  = P;
        L.last        = P;
    }
}

void deleteFirstParent(ListParent &L, adrDokumen &P) {
    P = L.first;
    if (P == NULL) return;
    if (L.first == L.last) {
        L.first = NULL;
        L.last  = NULL;
    } else {
        L.first       = P->next;
        L.first->prev = NULL;
    }
    P->next = NULL;
    P->prev = NULL;
}

void deleteLastParent(ListParent &L, adrDokumen &P) {
    P = L.last;
    if (P == NULL) return;
    if (L.first == L.last) {
        L.first = NULL;
        L.last  = NULL;
    } else {
        L.last       = P->prev;
        L.last->next = NULL;
    }
    P->next = NULL;
    P->prev = NULL;
}


void deleteAfterParent(ListParent &L, adrDokumen Prec, adrDokumen &P) {
    P = NULL;
    if (Prec == NULL || Prec->next == NULL) return;
    P = Prec->next;
    Prec->next = P->next;
    if (P->next != NULL) P->next->prev = Prec;
    else                 L.last = Prec;
    P->next = NULL;
    P->prev = NULL;
}

adrDokumen findParent(const ListParent &L, string id) {
    adrDokumen P = L.first;
    while (P != NULL) {
        if (P->idDokumen == id) return P;
        P = P->next;
    }
    return NULL;
}

bool deleteParent(ListParent &L, string id) {
    adrDokumen target = findParent(L, id);
    if (target == NULL) return false;

    adrDokumen P = NULL;
    if (target == L.first) {
        deleteFirstParent(L, P);
    } else if (target == L.last) {
        deleteLastParent(L, P);
    } else {
        deleteAfterParent(L, target->prev, P);
    }
    hapusSemuaRelasi(P);
    delete P;
    return true;
}

void printParent(const ListParent &L) {
    if (L.first == NULL) { cout << "  (list dokumen kosong)\n"; return; }
    adrDokumen P = L.first;
    while (P != NULL) {
        cout << "  [" << P->idDokumen << "] " << P->judul
             << " (" << P->tahun << ")\n";
        P = P->next;
    }
}

void createChild(ListChild &L) {
    L.first = NULL;
}

adrKategori alokasiChild(string id, string nama) {
    adrKategori C = new Kategori;
    C->idKategori   = id;
    C->namaKategori = nama;
    C->next         = NULL;
    return C;
}

void insertChild(ListChild &L, adrKategori C) {
    C->next = L.first;
    L.first = C;
}

void deleteFirstChild(ListChild &L, adrKategori &C) {
    C = L.first;
    if (C == NULL) return;
    L.first = C->next;
    C->next = NULL;
}

void deleteLastChild(ListChild &L, adrKategori &C) {
    C = NULL;
    if (L.first == NULL) return;
    if (L.first->next == NULL) {
        deleteFirstChild(L, C);
        return;
    }
    adrKategori Q = L.first;
    while (Q->next->next != NULL) Q = Q->next;
    C = Q->next;
    Q->next = NULL;
}

void deleteAfterChild(ListChild &L, adrKategori Prec, adrKategori &C) {
    (void)L;
    C = NULL;
    if (Prec == NULL || Prec->next == NULL) return;
    C = Prec->next;
    Prec->next = C->next;
    C->next = NULL;
}

adrKategori findChild(const ListChild &L, string id) {
    adrKategori C = L.first;
    while (C != NULL) {
        if (C->idKategori == id) return C;
        C = C->next;
    }
    return NULL;
}

bool deleteChild(ListChild &LC, ListParent &LP, string id) {
    adrKategori target = findChild(LC, id);
    if (target == NULL) return false;

    hapusRelasiKategori(LP, target);

    adrKategori C = NULL;
    if (target == LC.first) {
        deleteFirstChild(LC, C);
    } else {
        adrKategori Prec = LC.first;
        while (Prec->next != target) Prec = Prec->next;
        if (target->next == NULL) deleteLastChild(LC, C);
        else                      deleteAfterChild(LC, Prec, C);
    }
    delete C;
    return true;
}

void printChild(const ListChild &L) {
    if (L.first == NULL) { cout << "  (list kategori kosong)\n"; return; }
    adrKategori C = L.first;
    while (C != NULL) {
        cout << "  [" << C->idKategori << "] " << C->namaKategori << "\n";
        C = C->next;
    }
}


void createRelasi(adrDokumen D) {
    D->relasi = NULL;
}

adrRelasi alokasiRelasi(adrKategori C) {
    adrRelasi R = new Relasi;
    R->toChild = C;
    R->next    = NULL;
    return R;
}

void insertFirstRelasi(adrDokumen D, adrRelasi R) {
    R->next   = D->relasi;
    D->relasi = R;
}

void insertAfterRelasi(adrRelasi Prec, adrRelasi R) {
    R->next    = Prec->next;
    Prec->next = R;
}

adrRelasi findRelasi(adrDokumen D, adrKategori C) {
    adrRelasi R = D->relasi;
    while (R != NULL) {
        if (R->toChild == C) return R;
        R = R->next;
    }
    return NULL;
}


bool insertRelasi(adrDokumen D, adrKategori C) {
    if (findRelasi(D, C) != NULL) return false;

    adrRelasi R = alokasiRelasi(C);
    if (D->relasi == NULL ||
        bandingId(C->idKategori, D->relasi->toChild->idKategori) < 0) {
        insertFirstRelasi(D, R);
    } else {
        adrRelasi Prec = D->relasi;
        while (Prec->next != NULL &&
               bandingId(Prec->next->toChild->idKategori, C->idKategori) < 0) {
            Prec = Prec->next;
        }
        insertAfterRelasi(Prec, R);
    }
    return true;
}

void deleteFirstRelasi(adrDokumen D, adrRelasi &R) {
    R = D->relasi;
    if (R == NULL) return;
    D->relasi = R->next;
    R->next   = NULL;
}

void deleteLastRelasi(adrDokumen D, adrRelasi &R) {
    R = NULL;
    if (D->relasi == NULL) return;
    if (D->relasi->next == NULL) {
        deleteFirstRelasi(D, R);
        return;
    }
    adrRelasi Q = D->relasi;
    while (Q->next->next != NULL) Q = Q->next;
    R = Q->next;
    Q->next = NULL;
}

void deleteAfterRelasi(adrRelasi Prec, adrRelasi &R) {
    R = NULL;
    if (Prec == NULL || Prec->next == NULL) return;
    R = Prec->next;
    Prec->next = R->next;
    R->next = NULL;
}

bool deleteRelasi(adrDokumen D, adrKategori C) {
    adrRelasi target = findRelasi(D, C);
    if (target == NULL) return false;

    adrRelasi R = NULL;
    if (target == D->relasi) {
        deleteFirstRelasi(D, R);
    } else {
        adrRelasi Prec = D->relasi;
        while (Prec->next != target) Prec = Prec->next;
        if (target->next == NULL) deleteLastRelasi(D, R);
        else                      deleteAfterRelasi(Prec, R);
    }
    delete R;
    return true;
}

void hapusSemuaRelasi(adrDokumen D) {
    adrRelasi R = NULL;
    while (D->relasi != NULL) {
        deleteFirstRelasi(D, R);
        delete R;
    }
}


void hapusRelasiKategori(ListParent &LP, adrKategori C) {
    adrDokumen D = LP.first;
    while (D != NULL) {
        deleteRelasi(D, C);
        D = D->next;
    }
}


int countRelasi(adrDokumen D) {
    int n = 0;
    adrRelasi R = D->relasi;
    while (R != NULL) { n++; R = R->next; }
    return n;
}


void printAll(const ListParent &LP) {
    if (LP.first == NULL) { cout << "  (belum ada dokumen)\n"; return; }
    adrDokumen D = LP.first;
    while (D != NULL) {
        cout << "  [" << D->idDokumen << "] " << D->judul
             << " (" << D->tahun << ")\n";
        if (D->relasi == NULL) {
            cout << "      kategori : - (belum punya kategori)\n";
        } else {
            adrRelasi R = D->relasi;
            while (R != NULL) {
                cout << "      -> [" << R->toChild->idKategori << "] "
                     << R->toChild->namaKategori << "\n";
                R = R->next;
            }
        }
        D = D->next;
    }
}


void printDokumenByKategori(const ListParent &LP, const ListChild &LC, string idK) {
    adrKategori C = findChild(LC, idK);
    if (C == NULL) { cout << "  Kategori " << idK << " tidak ditemukan.\n"; return; }

    cout << "  Dokumen dengan kategori [" << C->idKategori << "] "
         << C->namaKategori << ":\n";
    int n = 0;
    adrDokumen D = LP.first;
    while (D != NULL) {
        if (findRelasi(D, C) != NULL) {
            cout << "    [" << D->idDokumen << "] " << D->judul
                 << " (" << D->tahun << ")\n";
            n++;
        }
        D = D->next;
    }
    if (n == 0) cout << "    (tidak ada dokumen)\n";
}


void printKategoriByDokumen(const ListParent &LP, string idD) {
    adrDokumen D = findParent(LP, idD);
    if (D == NULL) { cout << "  Dokumen " << idD << " tidak ditemukan.\n"; return; }

    cout << "  Kategori milik dokumen [" << D->idDokumen << "] " << D->judul << ":\n";
    if (D->relasi == NULL) { cout << "    (belum punya kategori)\n"; return; }
    adrRelasi R = D->relasi;
    while (R != NULL) {
        cout << "    [" << R->toChild->idKategori << "] "
             << R->toChild->namaKategori << "\n";
        R = R->next;
    }
}

void printTerbanyakTersedikit(const ListParent &LP) {
    if (LP.first == NULL) { cout << "  (belum ada dokumen)\n"; return; }

    int maxN = countRelasi(LP.first);
    int minN = maxN;
    for (adrDokumen D = LP.first->next; D != NULL; D = D->next) {
        int n = countRelasi(D);
        if (n > maxN) maxN = n;
        if (n < minN) minN = n;
    }

    cout << "  Kategori TERBANYAK (" << maxN << " kategori):\n";
    for (adrDokumen D = LP.first; D != NULL; D = D->next)
        if (countRelasi(D) == maxN)
            cout << "    [" << D->idDokumen << "] " << D->judul << "\n";

    cout << "  Kategori TERSEDIKIT (" << minN << " kategori):\n";
    for (adrDokumen D = LP.first; D != NULL; D = D->next)
        if (countRelasi(D) == minN)
            cout << "    [" << D->idDokumen << "] " << D->judul << "\n";
}

void hapusSemua(ListParent &LP, ListChild &LC) {
    adrDokumen P = NULL;
    while (LP.first != NULL) {
        deleteFirstParent(LP, P);
        hapusSemuaRelasi(P);
        delete P;
    }
    adrKategori C = NULL;
    while (LC.first != NULL) {
        deleteFirstChild(LC, C);
        delete C;
    }
}
