#include "turnamen.h"

void createList(ListTurnamen &L)
{
    L.first = nullptr;
}

adrParent createParent(string nama, string game, long long prizePool)
{
    adrParent P = new elmParent;
    P->info.nama = nama;
    P->info.game = game;
    P->info.prizePool = prizePool;
    P->next = nullptr;
    P->firstChild = nullptr;
    return P;
}

adrChild createChild(string idMatch, string timA, string timB, string skor, string status)
{
    adrChild C = new elmChild;
    C->info.idMatch = idMatch;
    C->info.timA = timA;
    C->info.timB = timB;
    C->info.skor = skor;
    C->info.status = status;
    C->next = nullptr;
    return C;
}

void insertParent(ListTurnamen &L, adrParent P)
{
    if (P == nullptr)
        return;
    if (L.first == nullptr)
    {
        L.first = P;
    }
    else
    {
        adrParent Q = L.first;
        while (Q->next != nullptr)
            Q = Q->next;
        Q->next = P;
    }
}

adrParent findParent(ListTurnamen L, string nama)
{
    adrParent P = L.first;
    while (P != nullptr)
    {
        if (P->info.nama == nama)
            return P;
        P = P->next;
    }
    return nullptr;
}

bool deleteParent(ListTurnamen &L, string nama)
{
    if (L.first == nullptr)
        return false;

    adrParent prev = nullptr;
    adrParent target = L.first;
    while (target != nullptr && target->info.nama != nama)
    {
        prev = target;
        target = target->next;
    }

    if (target == nullptr)
        return false;

    // Delete Child, jadi ketika dihapus ini ikut kehapus juga
    while (target->firstChild != nullptr)
    {
        adrChild C = target->firstChild;
        target->firstChild = C->next;
        delete C;
    }

    if (prev == nullptr)
        L.first = target->next;
    else
        prev->next = target->next;

    delete target;
    return true;
}

void printParent(ListTurnamen L)
{
    if (L.first == nullptr)
    {
        cout << "Belum ada turnamen." << endl;
        return;
    }
    int no = 1;
    for (adrParent P = L.first; P != nullptr; P = P->next)
    {
        cout << no++ << ". " << P->info.nama
             << " | Game: " << P->info.game
             << " | Prize Pool: " << P->info.prizePool << endl;
    }
}

void insertChild(adrParent P, adrChild C)
{
    if (P == nullptr || C == nullptr)
        return;
    if (P->firstChild == nullptr)
    {
        P->firstChild = C;
    }
    else
    {
        adrChild Q = P->firstChild;
        while (Q->next != nullptr)
            Q = Q->next;
        Q->next = C;
    }
}

adrChild findChild(adrParent P, string idMatch)
{
    if (P == nullptr)
        return nullptr;
    adrChild C = P->firstChild;
    while (C != nullptr)
    {
        if (C->info.idMatch == idMatch)
            return C;
        C = C->next;
    }
    return nullptr;
}

adrChild findChildAll(ListTurnamen L, string idMatch, adrParent &owner)
{
    owner = nullptr;
    for (adrParent P = L.first; P != nullptr; P = P->next)
    {
        adrChild C = findChild(P, idMatch);
        if (C != nullptr)
        {
            owner = P;
            return C;
        }
    }
    return nullptr;
}

bool deleteChild(adrParent P, string idMatch)
{
    if (P == nullptr || P->firstChild == nullptr)
        return false;

    adrChild target = nullptr;

    if (P->firstChild->info.idMatch == idMatch)
    {
        target = P->firstChild;
        P->firstChild = target->next;
    }
    else
    {
        adrChild prev = P->firstChild;
        while (prev->next != nullptr && prev->next->info.idMatch != idMatch)
        {
            prev = prev->next;
        }
        if (prev->next == nullptr)
            return false;
        target = prev->next;
        prev->next = target->next;
    }

    delete target;
    return true;
}

void printChild(adrParent P)
{
    if (P == nullptr)
    {
        cout << "Turnamen tidak ditemukan." << endl;
        return;
    }
    if (P->firstChild == nullptr)
    {
        cout << "   Belum ada pertandingan." << endl;
        return;
    }
    for (adrChild C = P->firstChild; C != nullptr; C = C->next)
    {
        cout << "   [" << C->info.idMatch << "] "
             << C->info.timA << " vs " << C->info.timB
             << " | Skor: " << C->info.skor
             << " | Status: " << C->info.status << endl;
    }
}

void printAll(ListTurnamen L)
{
    if (L.first == nullptr)
    {
        cout << "Belum ada turnamen." << endl;
        return;
    }
    for (adrParent P = L.first; P != nullptr; P = P->next)
    {
        cout << "Turnamen: " << P->info.nama
             << " | Game: " << P->info.game
             << " | Prize Pool: " << P->info.prizePool << endl;
        printChild(P);
        cout << "------------------------------------------" << endl;
    }
}

bool updateMatchResult(ListTurnamen L, string idMatch, string skorBaru, string statusBaru)
{
    adrParent owner;
    adrChild C = findChildAll(L, idMatch, owner);
    if (C == nullptr)
        return false;

    C->info.skor = skorBaru;
    C->info.status = statusBaru;
    return true;
}

int countChild(adrParent P)
{
    if (P == nullptr)
        return 0;
    int count = 0;
    for (adrChild C = P->firstChild; C != nullptr; C = C->next)
        count++;
    return count;
}

void showStatistics(ListTurnamen L)
{
    if (L.first == nullptr)
    {
        cout << "Belum ada data turnamen." << endl;
        return;
    }

    adrParent maxPrize = L.first;
    adrParent maxMatch = L.first;
    int maxMatchCount = countChild(L.first);
    long long totalPrize = 0;

    cout << "\n===== STATISTIK TURNAMEN =====" << endl;
    for (adrParent P = L.first; P != nullptr; P = P->next)
    {
        int total = 0, selesai = 0, live = 0, belum = 0;
        for (adrChild C = P->firstChild; C != nullptr; C = C->next)
        {
            total++;
            if (C->info.status == "Selesai")
                selesai++;
            else if (C->info.status == "Berlangsung")
                live++;
            else
                belum++;
        }

        cout << "- " << P->info.nama << ": " << total << " match "
             << "(Selesai: " << selesai << ", Berlangsung: " << live << ", Belum Main: " << belum << ")" << endl;

        totalPrize += P->info.prizePool;
        if (P->info.prizePool > maxPrize->info.prizePool)
            maxPrize = P;
        if (total > maxMatchCount)
        {
            maxMatchCount = total;
            maxMatch = P;
        }
    }

    cout << "------------------------------------------" << endl;
    cout << "Total Prize Pool Semua Turnamen : " << totalPrize << endl;
    cout << "Prize Pool Terbesar             : " << maxPrize->info.nama
         << " (" << maxPrize->info.prizePool << ")" << endl;
    cout << "Pertandingan Terbanyak          : " << maxMatch->info.nama
         << " (" << maxMatchCount << " match)" << endl;
}

void filterMatchByStatus(ListTurnamen L, string status)
{
    if (L.first == nullptr)
    {
        cout << "Belum ada data turnamen." << endl;
        return;
    }

    bool found = false;
    for (adrParent P = L.first; P != nullptr; P = P->next)
    {
        for (adrChild C = P->firstChild; C != nullptr; C = C->next)
        {
            if (C->info.status == status)
            {
                if (!found)
                    cout << "\nDaftar Pertandingan dengan Status \"" << status << "\":" << endl;
                found = true;
                cout << "  [" << P->info.nama << " | " << C->info.idMatch << "] "
                     << C->info.timA << " vs " << C->info.timB
                     << " | Skor: " << C->info.skor << endl;
            }
        }
    }

    if (!found)
        cout << "Tidak ada pertandingan dengan status \"" << status << "\"." << endl;
}
