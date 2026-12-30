#ifndef TURNAMEN_H
#define TURNAMEN_H

#include <iostream>
#include <string>
using namespace std;

struct Turnamen
{
    string nama;
    string game;
    long long prizePool;
};

struct Pertandingan
{
    string idMatch;
    string timA;
    string timB;
    string skor;
    string status;
};

typedef struct elmChild *adrChild;
typedef struct elmParent *adrParent;

struct elmChild
{
    Pertandingan info;
    adrChild next;
};

struct elmParent
{
    Turnamen info;
    adrParent next;
    adrChild firstChild;
};

struct ListTurnamen
{
    adrParent first;
};


void createList(ListTurnamen &L);
adrParent createParent(string nama, string game, long long prizePool);
adrChild createChild(string idMatch, string timA, string timB, string skor, string status);

void insertParent(ListTurnamen &L, adrParent P);
adrParent findParent(ListTurnamen L, string nama);
bool deleteParent(ListTurnamen &L, string nama);
void printParent(ListTurnamen L);

void insertChild(adrParent P, adrChild C);
adrChild findChild(adrParent P, string idMatch);
adrChild findChildAll(ListTurnamen L, string idMatch, adrParent &owner);
bool deleteChild(adrParent P, string idMatch);
void printChild(adrParent P);

void printAll(ListTurnamen L);

bool updateMatchResult(ListTurnamen L, string idMatch, string skorBaru, string statusBaru);
int countChild(adrParent P);
void showStatistics(ListTurnamen L);
void filterMatchByStatus(ListTurnamen L, string status);

bool updateParent(ListTurnamen L, adrParent P, string nama, string game, long long prizePool);
bool updateChild(ListTurnamen L, adrChild C, string idMatch, string timA, string timB, string skor, string status);
int countMatches(adrParent P);
int countAllMatches(ListTurnamen L);
adrParent findMaxPrizePool(ListTurnamen L);

bool isValidStatus(string status);

#endif