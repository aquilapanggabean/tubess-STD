#include "turnamen.h"
#include <limits>

void loadDummyData(ListTurnamen &L)
{
    adrParent P1 = createParent("Valorant Champions", "Valorant", 5000000000LL);
    adrParent P2 = createParent("M-Series", "Mobile Legends", 3000000000LL);
    adrParent P3 = createParent("The International", "Dota 2", 4000000000LL);

    insertParent(L, P1);
    insertParent(L, P2);
    insertParent(L, P3);

    insertChild(P1, createChild("V01", "Sentinels", "Fnatic", "2-1", "Selesai"));
    insertChild(P1, createChild("V02", "Paper Rex", "DRX", "0-0", "Belum Main"));
    insertChild(P1, createChild("V03", "LOUD", "EDG", "2-0", "Selesai"));
    insertChild(P2, createChild("M01", "RRQ Hoshi", "ONIC", "3-2", "Selesai"));
    insertChild(P2, createChild("M02", "EVOS", "Alter Ego", "1-1", "Berlangsung"));
    insertChild(P2, createChild("M03", "Bigetron", "Geek Fam", "0-0", "Belum Main"));
    // The International sengaja tanpa child untuk menguji status kosong dan penghapusan parent.
}

static string input(const string &label)
{
    string s;
    cout << label;
    getline(cin, s);
    return s;
}

static void menu()
{
    cout << "\n===== ESPORTS TOURNAMENT MANAGEMENT =====\n"
         << "1.  Tambah turnamen\n"
         << "2.  Tambah pertandingan\n"
         << "3.  Cari turnamen\n"
         << "4.  Cari pertandingan (seluruh turnamen)\n"
         << "5.  Update skor dan status pertandingan\n"
         << "6.  Filter pertandingan berdasarkan status\n"
         << "7.  Hapus pertandingan\n"
         << "8.  Hapus turnamen\n"
         << "9.  Tampilkan turnamen\n"
         << "10. Tampilkan pertandingan satu turnamen\n"
         << "11. Tampilkan semua (parent dan child)\n"
         << "12. Rekapitulasi dan statistik turnamen\n"
         << "0.  Keluar\n"
         << "Pilih: ";
}

int main()
{
    ListTurnamen L;
    createList(L);
    loadDummyData(L);

    int pilih = -1;
    while (pilih != 0)
    {
        menu();
        if (!(cin >> pilih))
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            pilih = -1;
            cout << "Input tidak valid." << endl;
            continue;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        switch (pilih)
        {
        case 1:
        {
            string nama = input("Nama turnamen: ");
            if (findParent(L, nama) != nullptr)
            {
                cout << "Turnamen sudah ada." << endl;
                break;
            }
            string game = input("Game: ");
            long long prize = 0;
            cout << "Prize pool: ";
            if (!(cin >> prize))
            {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Nominal prize pool tidak valid." << endl;
                break;
            }
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            insertParent(L, createParent(nama, game, prize));
            cout << "Turnamen ditambahkan." << endl;
            break;
        }
        case 2:
        {
            adrParent P = findParent(L, input("Nama turnamen: "));
            if (P == nullptr)
            {
                cout << "Turnamen tidak ditemukan." << endl;
                break;
            }
            string id = input("ID match: ");
            adrParent owner;
            if (findChildAll(L, id, owner) != nullptr)
            {
                cout << "ID match sudah dipakai." << endl;
                break;
            }
            string a = input("Tim A: ");
            string b = input("Tim B: ");
            string skor = input("Skor: ");
            string status = input("Status (Belum Main / Berlangsung / Selesai): ");
            insertChild(P, createChild(id, a, b, skor, status));
            cout << "Pertandingan ditambahkan." << endl;
            break;
        }
        case 3:
        {
            adrParent P = findParent(L, input("Nama turnamen: "));
            if (P == nullptr)
                cout << "Turnamen tidak ditemukan." << endl;
            else
            {
                cout << "Ditemukan: " << P->info.nama << " | " << P->info.game
                     << " | " << P->info.prizePool << endl;
                printChild(P);
            }
            break;
        }
        case 4:
        {
            adrParent owner;
            adrChild C = findChildAll(L, input("ID match: "), owner);
            if (C == nullptr)
                cout << "Pertandingan tidak ditemukan." << endl;
            else
                cout << "Ditemukan di turnamen " << owner->info.nama << ": "
                     << C->info.timA << " vs " << C->info.timB
                     << " | Skor: " << C->info.skor
                     << " | Status: " << C->info.status << endl;
            break;
        }
        case 5:
        {
            string id = input("ID match yang akan diupdate: ");
            adrParent owner;
            adrChild C = findChildAll(L, id, owner);
            if (C == nullptr)
            {
                cout << "Pertandingan tidak ditemukan." << endl;
                break;
            }
            cout << "Data saat ini (" << owner->info.nama << "): "
                 << C->info.timA << " vs " << C->info.timB
                 << " | Skor: " << C->info.skor
                 << " | Status: " << C->info.status << endl;
            string skorBaru = input("Skor baru: ");
            string statusBaru = input("Status baru (Belum Main / Berlangsung / Selesai): ");
            updateMatchResult(L, id, skorBaru, statusBaru);
            cout << "Data pertandingan diperbarui." << endl;
            break;
        }
        case 6:
        {
            string status = input("Masukkan status (Belum Main / Berlangsung / Selesai): ");
            filterMatchByStatus(L, status);
            break;
        }
        case 7:
        {
            adrParent P = findParent(L, input("Nama turnamen: "));
            if (P == nullptr)
            {
                cout << "Turnamen tidak ditemukan." << endl;
                break;
            }
            if (deleteChild(P, input("ID match: ")))
                cout << "Pertandingan dihapus." << endl;
            else
                cout << "Pertandingan tidak ditemukan atau belum ada pertandingan." << endl;
            break;
        }
        case 8:
            if (deleteParent(L, input("Nama turnamen: ")))
                cout << "Turnamen beserta seluruh pertandingannya dihapus." << endl;
            else
                cout << "Turnamen tidak ditemukan atau list kosong." << endl;
            break;
        case 9:
            printParent(L);
            break;
        case 10:
        {
            adrParent P = findParent(L, input("Nama turnamen: "));
            printChild(P);
            break;
        }
        case 11:
            printAll(L);
            break;
        case 12:
            showStatistics(L);
            break;
        case 0:
            cout << "Terima kasih." << endl;
            break;
        default:
            cout << "Menu tidak tersedia." << endl;
        }
    }

    while (L.first != nullptr)
        deleteParent(L, L.first->info.nama);

    return 0;
}
