#include <iostream>
#include <limits>
#include "mll.h"
using namespace std;

static string bacaString(const string &prompt) {
    string s;
    cout << prompt;
    getline(cin, s);
    return s;
}

static int bacaInt(const string &prompt) {
    while (true) {
        cout << prompt;
        int x;
        if (cin >> x) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return x;
        }
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "  Input harus berupa angka.\n";
    }
}

static void muatDataContoh(ListParent &LP, ListChild &LC) {
    const char *idK[]   = {"K1", "K2", "K3", "K4", "K5"};
    const char *namaK[] = {"Informatika", "Kesehatan", "Bisnis", "Pendidikan", "Sains"};
    for (int i = 0; i < 5; i++)
        if (findChild(LC, idK[i]) == NULL)
            insertChild(LC, alokasiChild(idK[i], namaK[i]));

    const char *idD[]    = {"D1", "D2", "D3", "D4", "D5", "D6"};
    const char *judulD[] = {"Modul C++", "Pola hidup", "Jurnal AI", "Startup", "Wirausaha", "Kimia"};
    int tahunD[]         = {2024, 2023, 2025, 2022, 2021, 2024};
    for (int i = 0; i < 6; i++)
        if (findParent(LP, idD[i]) == NULL)
            insertParent(LP, alokasiParent(idD[i], judulD[i], tahunD[i]));

    const char *rel[][2] = {
        {"D1","K1"},{"D1","K4"},
        {"D2","K2"},{"D2","K4"},
        {"D3","K1"},{"D3","K2"},{"D3","K5"},
        {"D4","K1"},{"D4","K3"},
        {"D5","K3"},{"D5","K4"},
        {"D6","K5"}
    };
    for (int i = 0; i < 12; i++) {
        adrDokumen D = findParent(LP, rel[i][0]);
        adrKategori C = findChild(LC, rel[i][1]);
        if (D && C) insertRelasi(D, C);
    }
}

static void tampilMenu() {
    cout << "\n=========================================\n"
         << "   PENGELOLAAN DATA DOKUMEN (MLL Model 2)\n"
         << "=========================================\n"
         << " 1. Tambah dokumen\n"
         << " 2. Tambah kategori\n"
         << " 3. Hubungkan dokumen - kategori\n"
         << " 4. Hapus dokumen\n"
         << " 5. Hapus kategori\n"
         << " 6. Tampilkan semua dokumen beserta kategorinya\n"
         << " 7. Tampilkan dokumen dari kategori tertentu\n"
         << " 8. Tampilkan kategori dari dokumen tertentu\n"
         << " 9. Dokumen dengan kategori terbanyak & tersedikit\n"
         << "10. Hapus relasi dokumen - kategori\n"
         << "11. Tampilkan daftar dokumen / kategori\n"
         << "12. Muat data contoh\n"
         << " 0. Keluar\n"
         << "-----------------------------------------\n";
}

int main() {
    ListParent LP;
    ListChild  LC;
    createParent(LP);
    createChild(LC);

    int pilih;
    do {
        tampilMenu();
        pilih = bacaInt("Pilih menu : ");
        cout << "\n";

        switch (pilih) {
        case 1: {
            string id = bacaString("ID dokumen    : ");
            if (id.empty()) { cout << "  ID tidak boleh kosong.\n"; break; }
            if (findParent(LP, id) != NULL) { cout << "  ID dokumen sudah dipakai.\n"; break; }
            string judul = bacaString("Judul         : ");
            int tahun    = bacaInt("Tahun         : ");
            insertParent(LP, alokasiParent(id, judul, tahun));
            cout << "  Dokumen berhasil ditambahkan.\n";
            break;
        }
        case 2: {
            string id = bacaString("ID kategori   : ");
            if (id.empty()) { cout << "  ID tidak boleh kosong.\n"; break; }
            if (findChild(LC, id) != NULL) { cout << "  ID kategori sudah dipakai.\n"; break; }
            string nama = bacaString("Nama kategori : ");
            insertChild(LC, alokasiChild(id, nama));
            cout << "  Kategori berhasil ditambahkan.\n";
            break;
        }
        case 3: {
            string idD = bacaString("ID dokumen    : ");
            adrDokumen D = findParent(LP, idD);
            if (D == NULL) { cout << "  Dokumen tidak ditemukan.\n"; break; }
            string idK = bacaString("ID kategori   : ");
            adrKategori C = findChild(LC, idK);
            if (C == NULL) { cout << "  Kategori tidak ditemukan.\n"; break; }
            if (insertRelasi(D, C)) cout << "  Relasi berhasil dibuat.\n";
            else                    cout << "  Relasi sudah ada (tidak boleh ganda).\n";
            break;
        }
        case 4: {
            string id = bacaString("ID dokumen yang dihapus : ");
            if (deleteParent(LP, id)) cout << "  Dokumen beserta relasinya dihapus.\n";
            else                      cout << "  Dokumen tidak ditemukan.\n";
            break;
        }
        case 5: {
            string id = bacaString("ID kategori yang dihapus : ");
            if (deleteChild(LC, LP, id)) cout << "  Kategori beserta seluruh relasinya dihapus.\n";
            else                         cout << "  Kategori tidak ditemukan.\n";
            break;
        }
        case 6:
            cout << "DATA SELURUH DOKUMEN:\n";
            printAll(LP);
            break;
        case 7: {
            string idK = bacaString("ID kategori : ");
            printDokumenByKategori(LP, LC, idK);
            break;
        }
        case 8: {
            string idD = bacaString("ID dokumen : ");
            printKategoriByDokumen(LP, idD);
            break;
        }
        case 9:
            printTerbanyakTersedikit(LP);
            break;
        case 10: {
            string idD = bacaString("ID dokumen  : ");
            adrDokumen D = findParent(LP, idD);
            if (D == NULL) { cout << "  Dokumen tidak ditemukan.\n"; break; }
            string idK = bacaString("ID kategori : ");
            adrKategori C = findChild(LC, idK);
            if (C == NULL) { cout << "  Kategori tidak ditemukan.\n"; break; }
            if (deleteRelasi(D, C)) cout << "  Relasi dihapus.\n";
            else                    cout << "  Relasi tidak ditemukan.\n";
            break;
        }
        case 11:
            cout << "DAFTAR DOKUMEN:\n";  printParent(LP);
            cout << "DAFTAR KATEGORI:\n"; printChild(LC);
            break;
        case 12:
            muatDataContoh(LP, LC);
            cout << "  Data contoh (D1-D6, K1-K5) dimuat.\n";
            break;
        case 0:
            cout << "Terima kasih.\n";
            break;
        default:
            cout << "  Menu tidak valid.\n";
        }
    } while (pilih != 0);

    return 0;
}
