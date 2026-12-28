#ifndef INTERFACE_H_INCLUDED
#define INTERFACE_H_INCLUDED
#define MARGIN "                             "

#include <print>
#include <fstream>
#include <sstream>
#include <string>
#include <cstdlib>

void showListChall(ListChall L);
void showListUser(CTFData data);
void showListTeam(ListTeam L, ListUser LU);
void showListRel(CTFData data);

void dashboard(CTFData &data);
void addDataMenu(CTFData &data);
void deleteDataMenu(CTFData &data);
void editDataMenu(CTFData &data);
void cekScoreboard(CTFData &data);

//interface
void cls();
void printHeader();
void deleteDataMenu(CTFData &data);
void editDataMenu(CTFData &data);
void cekScoreboard(CTFData &data);
void playMenu(CTFData &data);

// Data Injector (gapenting)
void injectDataTeam(ListTeam &L, string namaFile);
void injectDataUser(ListUser &L, string namaFile);
void injectDataChall(ListChall &L, string namaFile);
void injectDataRel(CTFData &data, string namaFile);
void injectAllData(CTFData &data);

#endif