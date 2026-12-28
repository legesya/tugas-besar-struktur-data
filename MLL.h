#ifndef MLL_H_INCLUDED
#define MLL_H_INCLUDED
#include <iostream>

using namespace std;

//deklarasi address setiap elemen
typedef struct elmRel *adrRel;
typedef struct elmChall *adrChall;
typedef struct elmUser *adrUser;
typedef struct elmTeam *adrTeam;

//list Relasi
struct infoRel {
    string submittedTime;
    string submittedFlag;
};

struct elmRel {
    infoRel info;
    adrRel next;
    adrRel prev;
    adrUser user;
    adrChall chall;
};

struct ListRel {
    adrRel first;
    adrRel last;
};

//list Challenge
struct infoChall {
    string namaChallenge;
    string idChallenge;
    string kategori;
    string flag;
    int poin;
};

struct elmChall {
    infoChall info;
    adrChall next;
    adrChall prev;
};

struct ListChall {
    adrChall first;
    adrChall last;
};

//list User
struct infoUser {
    string username;
    string idUser;
    string idTeam; 
    string asalUniv;
};

struct elmUser {
    infoUser info;
    adrUser next;
    adrUser prev;
};

struct ListUser {
    adrUser first;
    adrUser last;
};

// list Team
struct infoTeam {
    string namaTeam;
    string idTeam;
    string status;
    ListChall solvedChallenge;
    int poin;
};

struct elmTeam {
    infoTeam info;
    adrTeam next;
    adrTeam prev;
};

struct ListTeam {
    adrTeam first;
    adrTeam last;
};

// list CTFData
struct CTFData {
    ListUser user;
    ListChall challenge;
    ListRel relation;
    ListTeam team;
};


void createListUser(ListUser &L);
void createListChall(ListChall &L);
void createListRel(ListRel &L);
void createListTeam(ListTeam &L);

adrUser allocateUser(infoUser data);
void deallocateUser(adrUser &P);
adrChall allocateChall(infoChall data);
void deallocateChall(adrChall &P);
adrRel allocateRel(infoRel data, adrChall dataChall, adrUser dataUser);
void deallocateRel(adrRel &P);
adrTeam allocateTeam(infoTeam data);
void deallocateTeam(adrTeam &P);

bool isEmptyUser(ListUser L);
bool isEmptyChall(ListChall L);
bool isEmptyRel(ListRel L);
bool isEmptyTeam(ListTeam L);

void insertLastChall(ListChall &L, adrChall P);
void insertFirstUser(ListUser &L, adrUser P);
void insertLastTeam(ListTeam &L, adrTeam P);
void insertLastRel(ListRel &L, adrRel P);

void deleteChall(CTFData &data, adrChall P);
void deleteUser(CTFData &data, adrUser P);
void deleteRel(ListRel &L, adrRel P);
void deleteTeam(CTFData &data, adrTeam P);

adrUser searchUser(ListUser L, string idUser);
adrChall searchChall(ListChall L, string idChallenge);
adrTeam searchTeam(ListTeam L, string idTeam);

void solvedChallChecker(CTFData &data);
void submitFlag(CTFData &data, string idUser, string idChallenge, infoRel relData);

adrTeam getUsersTeam(CTFData data, string idTeam);

void addTeam(ListTeam &L, infoTeam data);
void addUser(ListUser &L, infoUser data);
void addChall(ListChall &L, infoChall data);

void editUser(adrUser P);
void editChall(adrChall P);
void editTeam(adrTeam P);

#endif