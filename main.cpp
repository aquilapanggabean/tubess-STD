#include "turnamen.h"
#include <sstream>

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
}

static string input(const string &label)
{
    string s;
    cout << label;

    if (!getline(cin, s))
        return "";

    size_t awal = s.find_first_not_of(" \t\r");

    if (awal == string::npos)
        return "";

    size_t akhir = s.find_last_not_of(" \t\r");

    return s.substr(awal, akhir - awal + 1);
}

static bool readPrizePool(const string &label, long long &prize)
{
    string raw = input(label);

    if (cin.fail())
        return false;

    istringstream nilai(raw);

    if (!(nilai >> prize) || prize < 0)
        return false;

    nilai >> ws;

    return nilai.eof();
}

static int pilihMenu()
{
    string raw = input("Pilih: ");

    if (cin.fail())
        return 0;

    int pilih;
    istringstream nilai(raw);

    if (!(nilai >> pilih))
        return -1;

    nilai >> ws;

    if (!nilai.eof())
        return -1;

    return pilih;
}

static void editTurnamen(ListTurnamen L)
{
    adrParent P = findParent(L, input("Nama turnamen: "));

    if (P == nullptr)
    {
        cout << "Turnamen tidak ditemukan." << endl;
        return;
    }

    cout << "\n===== EDIT TURNAMEN =====" << endl;
    cout << "1. Edit nama" << endl;
    cout << "2. Edit game" << endl;
    cout << "3. Edit prize pool" << endl;
    cout << "4. Edit semua data" << endl;
    cout << "0. Kembali" << endl;

    string edit = input("Pilih: ");

    if (edit == "0")
        return;

    if (edit != "1" && edit != "2" && edit != "3" && edit != "4")
    {
        cout << "Pilihan tidak valid." << endl;
        return;
    }

    string nama = P->info.nama;
    string game = P->info.game;
    long long prize = P->info.prizePool;

    if (edit == "1" || edit == "4")
        nama = input("Nama baru: ");

    if (edit == "2" || edit == "4")
        game = input("Game baru: ");

    if (edit == "3" || edit == "4")
    {
        if (!readPrizePool("Prize pool baru: ", prize))
        {
            cout << "Nominal prize pool tidak valid." << endl;
            return;
        }
    }

    if (updateParent(L, P, nama, game, prize))
        cout << "Turnamen berhasil diperbarui." << endl;
    else
        cout << "Data tidak valid atau nama sudah digunakan." << endl;
}

static void editPertandingan(ListTurnamen L)
{
    adrParent owner;
    adrChild C = findChildAll(L, input("ID match: "), owner);

    if (C == nullptr)
    {
        cout << "Pertandingan tidak ditemukan." << endl;
        return;
    }

    cout << "Turnamen: " << owner->info.nama << endl;
    cout << "\n===== EDIT PERTANDINGAN =====" << endl;
    cout << "1. Edit ID match" << endl;
    cout << "2. Edit tim A" << endl;
    cout << "3. Edit tim B" << endl;
    cout << "4. Edit skor" << endl;
    cout << "5. Edit status" << endl;
    cout << "6. Edit semua data" << endl;
    cout << "7. Update skor dan status" << endl;
    cout << "0. Kembali" << endl;

    string edit = input("Pilih: ");

    if (edit == "0")
        return;

    if (edit == "7")
    {
        string skorBaru = input("Skor baru: ");
        string statusBaru = input("Status baru (Belum Main / Berlangsung / Selesai): ");

        if (updateMatchResult(L, C->info.idMatch, skorBaru, statusBaru))
            cout << "Data pertandingan diperbarui." << endl;
        else
            cout << "Skor atau status tidak valid." << endl;

        return;
    }

    if (edit != "1" && edit != "2" && edit != "3" && edit != "4" && edit != "5" && edit != "6")
    {
        cout << "Pilihan tidak valid." << endl;
        return;
    }

    string id = C->info.idMatch;
    string a = C->info.timA;
    string b = C->info.timB;
    string skor = C->info.skor;
    string status = C->info.status;

    if (edit == "1" || edit == "6")
        id = input("ID match baru: ");

    if (edit == "2" || edit == "6")
        a = input("Tim A baru: ");

    if (edit == "3" || edit == "6")
        b = input("Tim B baru: ");

    if (edit == "4" || edit == "6")
        skor = input("Skor baru: ");

    if (edit == "5" || edit == "6")
        status = input("Status baru (Belum Main / Berlangsung / Selesai): ");

    if (updateChild(L, C, id, a, b, skor, status))
        cout << "Pertandingan berhasil diperbarui." << endl;
    else
        cout << "Data tidak valid, status tidak dikenal, atau ID sudah digunakan." << endl;
}

static void menuTurnamen(ListTurnamen &L)
{
    while (true)
    {
        cout << "\n===== KELOLA TURNAMEN =====" << endl;
        cout << "1. Tambah turnamen" << endl;
        cout << "2. Cari turnamen" << endl;
        cout << "3. Edit turnamen" << endl;
        cout << "4. Hapus turnamen" << endl;
        cout << "5. Tampilkan turnamen" << endl;
        cout << "0. Kembali" << endl;

        int pilih = pilihMenu();

        if (pilih == 1)
        {
            string nama = input("Nama turnamen: ");

            if (findParent(L, nama) != nullptr)
            {
                cout << "Turnamen sudah ada." << endl;
                continue;
            }

            string game = input("Game: ");
            long long prize = 0;

            if (!readPrizePool("Prize pool: ", prize))
            {
                cout << "Nominal prize pool tidak valid." << endl;
                continue;
            }

            if (nama.empty() || game.empty())
            {
                cout << "Nama dan game tidak boleh kosong." << endl;
                continue;
            }

            insertParent(L, createParent(nama, game, prize));

            cout << "Turnamen ditambahkan." << endl;
        }
        else if (pilih == 2)
        {
            adrParent P = findParent(L, input("Nama turnamen: "));

            if (P == nullptr)
            {
                cout << "Turnamen tidak ditemukan." << endl;
            }
            else
            {
                cout << "Ditemukan: " << P->info.nama << " | " << P->info.game << " | " << P->info.prizePool << endl;
                printChild(P);
            }
        }
        else if (pilih == 3)
        {
            editTurnamen(L);
        }
        else if (pilih == 4)
        {
            if (deleteParent(L, input("Nama turnamen: ")))
                cout << "Turnamen beserta seluruh pertandingannya dihapus." << endl;
            else
                cout << "Turnamen tidak ditemukan atau list kosong." << endl;
        }
        else if (pilih == 5)
        {
            printParent(L);
        }
        else if (pilih == 0)
        {
            return;
        }
        else
        {
            cout << "Pilihan tidak valid." << endl;
        }
    }
}

static void menuPertandingan(ListTurnamen L)
{
    while (true)
    {
        cout << "\n===== KELOLA PERTANDINGAN =====" << endl;
        cout << "1. Tambah pertandingan" << endl;
        cout << "2. Cari pertandingan (seluruh turnamen)" << endl;
        cout << "3. Edit pertandingan" << endl;
        cout << "4. Hapus pertandingan" << endl;
        cout << "5. Tampilkan pertandingan satu turnamen" << endl;
        cout << "6. Filter pertandingan berdasarkan status" << endl;
        cout << "0. Kembali" << endl;

        int pilih = pilihMenu();

        if (pilih == 1)
        {
            adrParent P = findParent(L, input("Nama turnamen: "));

            if (P == nullptr)
            {
                cout << "Turnamen tidak ditemukan." << endl;
                continue;
            }

            string id = input("ID match: ");
            adrParent owner;

            if (findChildAll(L, id, owner) != nullptr)
            {
                cout << "ID match sudah dipakai." << endl;
                continue;
            }

            string a = input("Tim A: ");
            string b = input("Tim B: ");
            string skor = input("Skor: ");
            string status = input("Status (Belum Main / Berlangsung / Selesai): ");

            if (id.empty() || a.empty() || b.empty() || skor.empty() || !isValidStatus(status))
            {
                cout << "Data pertandingan atau status tidak valid." << endl;
                continue;
            }

            insertChild(P, createChild(id, a, b, skor, status));

            cout << "Pertandingan ditambahkan." << endl;
        }
        else if (pilih == 2)
        {
            adrParent owner;
            adrChild C = findChildAll(L, input("ID match: "), owner);

            if (C == nullptr)
                cout << "Pertandingan tidak ditemukan." << endl;
            else
                cout << "Ditemukan di turnamen " << owner->info.nama << ": " << C->info.timA << " vs " << C->info.timB << " | Skor: " << C->info.skor << " | Status: " << C->info.status << endl;
        }
        else if (pilih == 3)
        {
            editPertandingan(L);
        }
        else if (pilih == 4)
        {
            adrParent P = findParent(L, input("Nama turnamen: "));

            if (P == nullptr)
            {
                cout << "Turnamen tidak ditemukan." << endl;
                continue;
            }

            if (deleteChild(P, input("ID match: ")))
                cout << "Pertandingan dihapus." << endl;
            else
                cout << "Pertandingan tidak ditemukan atau belum ada pertandingan." << endl;
        }
        else if (pilih == 5)
        {
            adrParent P = findParent(L, input("Nama turnamen: "));
            printChild(P);
        }
        else if (pilih == 6)
        {
            string status = input("Masukkan status (Belum Main / Berlangsung / Selesai): ");

            if (!isValidStatus(status))
                cout << "Status tidak valid." << endl;
            else
                filterMatchByStatus(L, status);
        }
        else if (pilih == 0)
        {
            return;
        }
        else
        {
            cout << "Pilihan tidak valid." << endl;
        }
    }
}

static void menuStatistik(ListTurnamen L)
{
    while (true)
    {
        cout << "\n===== STATISTIK TURNAMEN =====" << endl;
        cout << "1. Rekapitulasi seluruh turnamen" << endl;
        cout << "2. Hitung pertandingan satu turnamen" << endl;
        cout << "3. Hitung seluruh pertandingan" << endl;
        cout << "4. Turnamen dengan prize pool terbesar" << endl;
        cout << "0. Kembali" << endl;

        int pilih = pilihMenu();

        if (pilih == 1)
        {
            showStatistics(L);
        }
        else if (pilih == 2)
        {
            adrParent P = findParent(L, input("Nama turnamen: "));

            if (P == nullptr)
                cout << "Turnamen tidak ditemukan." << endl;
            else
                cout << "Jumlah pertandingan: " << countMatches(P) << endl;
        }
        else if (pilih == 3)
        {
            cout << "Total seluruh pertandingan: " << countAllMatches(L) << endl;
        }
        else if (pilih == 4)
        {
            adrParent P = findMaxPrizePool(L);

            if (P == nullptr)
                cout << "Belum ada turnamen." << endl;
            else
                cout << "Nama turnamen: " << P->info.nama << " | Prize pool: " << P->info.prizePool << endl;
        }
        else if (pilih == 0)
        {
            return;
        }
        else
        {
            cout << "Pilihan tidak valid." << endl;
        }
    }
}

int main()
{
    ListTurnamen L;
    createList(L);
    loadDummyData(L);

    int pilih = -1;

    while (pilih != 0)
    {
        cout << "\n===== ESPORTS TOURNAMENT MANAGEMENT =====" << endl;
        cout << "1. Kelola turnamen" << endl;
        cout << "2. Kelola pertandingan" << endl;
        cout << "3. Tampilkan seluruh data" << endl;
        cout << "4. Statistik turnamen" << endl;
        cout << "0. Keluar" << endl;

        pilih = pilihMenu();

        if (pilih == 1)
        {
            menuTurnamen(L);
        }
        else if (pilih == 2)
        {
            menuPertandingan(L);
        }
        else if (pilih == 3)
        {
            printAll(L);
        }
        else if (pilih == 4)
        {
            menuStatistik(L);
        }
        else if (pilih == 0)
        {
            cout << "Terima kasih." << endl;
        }
        else
        {
            cout << "Pilihan tidak valid." << endl;
        }
    }

    while (L.first != nullptr)
        deleteParent(L, L.first->info.nama);

    return 0;
}