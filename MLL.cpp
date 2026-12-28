#include <iostream>
#include "MLL.h"
#include "utility.h"
using namespace std;

// Create List
void createListUser(ListUser &L) {
    L.first = nullptr;
    L.last = nullptr;
}

void createListChall(ListChall &L) {
    L.first = nullptr;
    L.last = nullptr;
}

void createListRel(ListRel &L) {
    L.first = nullptr;
    L.last = nullptr;
}

void createListTeam(ListTeam &L) {
    L.first = nullptr;
    L.last = nullptr;
}

// Allocate & Deallocate
adrUser allocateUser(infoUser data) {
    adrUser P = new elmUser;
    P->info.asalUniv = data.asalUniv;
    P->info.username = data.username;
    P->info.idUser = data.idUser;
    P->info.idTeam = data.idTeam;
    P->next = nullptr;
    P->prev = nullptr;
    return P;
}

void deallocateUser(adrUser &P) {
    delete P;
    P = nullptr;
}

adrChall allocateChall(infoChall data) {
    adrChall P = new elmChall; 
    P->info.namaChallenge = data.namaChallenge;
    P->info.idChallenge = data.idChallenge;
    P->info.kategori = data.kategori;
    P->info.flag = data.flag;
    P->info.poin = data.poin;
    P->next = nullptr;
    P->prev = nullptr;
    return P;
}

void deallocateChall(adrChall &P) {
    delete P;
    P = nullptr;
}

adrRel allocateRel(infoRel data, adrChall dataChall, adrUser dataUser) {
    adrRel P = new elmRel;
    P->info.submittedFlag = data.submittedFlag;
    P->info.submittedTime = data.submittedTime;
    P->next = nullptr;
    P->prev = nullptr;
    P->chall = dataChall;
    P->user = dataUser;
    return P;
}

void deallocateRel(adrRel &P) {
    delete P;
    P = nullptr;
}

adrTeam allocateTeam(infoTeam data) {
    adrTeam P = new elmTeam;
    P->info.namaTeam = data.namaTeam;
    P->info.idTeam = data.idTeam;
    P->info.status = data.status;
    createListChall(P->info.solvedChallenge);
    P->info.poin = 0;
    P->next = nullptr;
    P->prev = nullptr;
    return P;
}

void deallocateTeam(adrTeam &P) {
    delete P;
    P = nullptr;
}

// isEmpty
bool isEmptyUser(ListUser L) {
    return L.first == nullptr && L.last == nullptr;
}

bool isEmptyChall(ListChall L) {
    return L.first == nullptr && L.last == nullptr;
}

bool isEmptyRel(ListRel L) {
    return L.first == nullptr && L.last == nullptr;
}

bool isEmptyTeam(ListTeam L) {
    return L.first == nullptr && L.last == nullptr;
}

// Insert
void insertLastChall(ListChall &L, adrChall P) {
    if (isEmptyChall(L)) {
        L.first = P;
        L.last = P;
    }else {
        L.last->next = P;
        P->prev = L.last;
        L.last = P;
    }
}

void insertFirstUser(ListUser &L, adrUser P) {
    if (isEmptyUser(L)) {
        L.first = P;
        L.last = P;
    } else {
        L.first->prev = P;
        P->next = L.first;
        L.first = P;
    }
}

void insertLastTeam(ListTeam &L, adrTeam P) {
    if (isEmptyTeam(L)) {
        L.first = P;
        L.last = P;
    } else {
        L.last->next = P;
        P->prev = L.last;
        L.last = P;
    }
}

void insertLastRel(ListRel &L, adrRel P) {
    if (isEmptyRel(L)) {
        L.first = P;
        L.last = P;
    }else {
        L.last->next = P;
        P->prev = L.last;
        L.last = P;
    }
}





// Delete
// catetan : pointer P untuk setiap fungsi delete jangan sampe null, nanti di main.cpp atur aja
void deleteChall(CTFData &data, adrChall P) {
    ListChall &L = data.challenge;
    ListRel &LR = data.relation;
    ListTeam &LT = data.team;
    adrRel Q, temp;
    adrTeam R;
    adrChall S, tempC;

    if (P == L.first && P == L.last) {
        L.first = nullptr;
        L.last = nullptr;
    }else if (P == L.first) {
        L.first = L.first->next;
        L.first->prev = nullptr;
        P->next = nullptr;
    }else if (P == L.last) {
        L.last = L.last->prev;
        L.last->next = nullptr;
        P->prev = nullptr;
    }else if (P != nullptr && L.first != nullptr && L.last != nullptr) {
        P->prev->next = P->next;
        P->next->prev = P->prev;
        P->next = nullptr;
        P->prev = nullptr;
    }
    Q = LR.first;
    while (Q != nullptr) {
        if (Q->chall == P) {
            temp = Q;
            Q = Q->next;
            deleteRel(LR, temp);
        }else {
            Q = Q->next;
        }
    }
    R = LT.first;
    while (R != nullptr) {
        S = R->info.solvedChallenge.first;
        while (S != nullptr) {
            if (S->info.idChallenge == P->info.idChallenge) {
                tempC = S;
                S = S->next;
                if (tempC == R->info.solvedChallenge.first && tempC == R->info.solvedChallenge.last) {
                    R->info.solvedChallenge.first = nullptr;
                    R->info.solvedChallenge.last = nullptr;
                }else if (tempC == R->info.solvedChallenge.first) {
                    R->info.solvedChallenge.first = R->info.solvedChallenge.first->next;
                    R->info.solvedChallenge.first->prev = nullptr;
                    tempC->next = nullptr;
                }else if (tempC == R->info.solvedChallenge.last) {
                    R->info.solvedChallenge.last = R->info.solvedChallenge.last->prev;
                    R->info.solvedChallenge.last->next = nullptr;
                    tempC->prev = nullptr;
                }else if (tempC != nullptr && R->info.solvedChallenge.first != nullptr && R->info.solvedChallenge.last != nullptr) {
                    tempC->prev->next = tempC->next;
                    tempC->next->prev = tempC->prev;
                    tempC->next = nullptr;
                    tempC->prev = nullptr;
                }
                R->info.poin = R->info.poin - tempC->info.poin;
                deallocateChall(tempC);
            }else {
                S = S->next;
            }
        }
        R = R->next;
    }
    deallocateChall(P);
}

void deleteUser(CTFData &data, adrUser P) {
    ListUser &L = data.user;
    ListRel &LR = data.relation;
    adrRel Q, temp;
    if (P == L.first && P == L.last) {
        L.first = nullptr;
        L.last = nullptr;
    }else if (P == L.first) {
        L.first = L.first->next;
        L.first->prev = nullptr;
        P->next = nullptr;
    }else if (P == L.last) {
        L.last = L.last->prev;
        L.last->next = nullptr;
        P->prev = nullptr;
    }else if (P != nullptr && L.first != nullptr && L.last != nullptr) {
        P->prev->next = P->next;
        P->next->prev = P->prev;
        P->next = nullptr;
        P->prev = nullptr;
    }
    Q = LR.first;
    while (Q != nullptr) {
        if (Q->user == P) {
            temp = Q;
            Q = Q->next;
            deleteRel(LR, temp);
        }else {
            Q = Q->next;
        }
    }
    deallocateUser(P);
}

void deleteRel(ListRel &L, adrRel P) {
    if (P == L.first && P == L.last) {
        L.first = nullptr;
        L.last = nullptr;
    }else if (P == L.first) {
        L.first = L.first->next;
        L.first->prev = nullptr;
        P->next = nullptr;
    }else if (P == L.last) {
        L.last = L.last->prev;
        L.last->next = nullptr;
        P->prev = nullptr;
    }else if (P != nullptr && L.first != nullptr && L.last != nullptr) {
        P->prev->next = P->next;
        P->next->prev = P->prev;
        P->next = nullptr;
        P->prev = nullptr;
    }
    deallocateRel(P);
}

void deleteTeam(CTFData &data, adrTeam P){
    ListTeam &L = data.team;
    ListUser LU = data.user;
    adrChall Q, temp;
    adrUser U = LU.first;
    while (U != nullptr) {
        if (U->info.idTeam == P->info.idTeam) {
            U->info.idTeam = "-";
        }
        U = U->next;
    }

    if (P == L.first && P == L.last){
        L.first = nullptr;
        L.last = nullptr;
    } else if (P == L.first){
        L.first = L.first->next;
        L.first->prev = nullptr;
        P->next = nullptr;
    } else if (P == L.last){
        L.last = L.last->prev;
        L.last->next = nullptr;
        P->prev = nullptr;
    } else if (P != nullptr && L.first != nullptr && L.last != nullptr){
        P->prev->next = P->next;
        P->next->prev = P->prev;
        P->next = nullptr;
        P->prev = nullptr;
    }
    Q = P->info.solvedChallenge.first;
    while (Q != nullptr) {
        temp = Q;
        Q = Q->next;
        deallocateChall(temp);
    }
    deallocateTeam(P);
}


// Search
adrUser searchUser(ListUser L, string idUser) {
    adrUser P;
    P = L.first;
    while (P != nullptr && P -> info.idUser != idUser) {
        P = P -> next;
    }
    return P;
}

adrChall searchChall(ListChall L, string idChallenge) {
    adrChall P;
    P = L.first;
    while (P != nullptr && P -> info.idChallenge != idChallenge) {
        P = P -> next;
    }
    return P;
}

adrTeam searchTeam(ListTeam L, string idTeam) {
    adrTeam P;
    P = L.first;
    while (P != nullptr && P -> info.idTeam != idTeam) {
        P = P -> next;
    }
    return P;
}


//Add 
void addTeam(ListTeam &L, infoTeam data) {
    adrTeam P = L.first;
    adrTeam Q;
    bool found = false;
    
    while (P != nullptr && !found) {
        if (data.idTeam == P -> info.idTeam) {
            found = true;
        } else {
            P = P -> next;
        }
    }
    if (found) {
        cout << MARGIN"[ERROR] " << P -> info.namaTeam << " already exists ₍^. .^₎⟆." << endl;
    } else {
        Q = allocateTeam(data);
        insertLastTeam(L, Q);
        cout << MARGIN"[Success] " << Q -> info.namaTeam << " has been added ≽^•⩊•^≼." << endl; 
    }
}

void addUser(ListUser &L, infoUser data) {
    adrUser P = L.first;
    adrUser Q;
    bool found = false;
    
    while (P != nullptr && !found) {
        if (data.idUser == P -> info.idUser) {
            found = true;
        } else {
            P = P -> next;
        }
    }
    if (found) {
        cout << MARGIN"[ERROR] " << P -> info.username << " already exists ₍^. .^₎⟆." << endl;
    } else {
        Q = allocateUser(data);
        insertFirstUser(L, Q);
        cout << MARGIN"[Success] " << Q -> info.username << " has been added ≽^•⩊•^≼." << endl; 
    }
}

void addChall(ListChall &L, infoChall data) {
    adrChall P = L.first;
    adrChall Q;
    bool found = false;
    
    while (P != nullptr && !found) {
        if (data.idChallenge == P -> info.idChallenge) {
            found = true;
        } else {
            P = P -> next;
        }
    }
    if (found) {
        cout << MARGIN"[ERROR] " << P -> info.namaChallenge << " already exists ₍^. .^₎⟆." << endl;
    } else {
        Q = allocateChall(data);
        insertLastChall(L, Q);
        cout << MARGIN"[Success] " << Q -> info.namaChallenge << " has been added ≽^•⩊•^≼." << endl; 
    }
}


//ngedit
void editUser(adrUser P) {
    string input;
    cls();
    printHeader();
    printf(MARGIN"┌─────────────────────────────────────┬──────────────────────────────────────┬──────────────────────────────────────────┐\n");
    printf(MARGIN"│\033[42;30m %-35s \033[0m│ %-36s │ %-40s │\n", P->info.username.c_str(), P->info.idTeam.c_str(), P->info.asalUniv.c_str());
    printf(MARGIN"└─────────────────────────────────────┴──────────────────────────────────────┴──────────────────────────────────────────┘\n");
    cout << MARGIN"Masukkan nilai baru untuk data yang diedit (Tekan **Enter** untuk tetap menggunakan nilai lama)" << endl;
    cout << MARGIN"Nama User: ";
    getline(cin, input);
    if (input != "") {
        P->info.username = input;
    }
    cls();
    printHeader();
    printf(MARGIN"┌─────────────────────────────────────┬──────────────────────────────────────┬──────────────────────────────────────────┐\n");
    printf(MARGIN"│ %-35s │\033[42;30m %-36s \033[0m│ %-40s │\n", P->info.username.c_str(), P->info.idTeam.c_str(), P->info.asalUniv.c_str());
    printf(MARGIN"└─────────────────────────────────────┴──────────────────────────────────────┴──────────────────────────────────────────┘\n");
    cout << MARGIN"Masukkan nilai baru untuk data yang diedit (Tekan **Enter** untuk tetap menggunakan nilai lama)" << endl;
    cout << MARGIN"ID Team: ";
    getline(cin, input);
    if (input != "") {
        P->info.idTeam = input;
    }
    cls();
    printHeader();
    printf(MARGIN"┌─────────────────────────────────────┬──────────────────────────────────────┬──────────────────────────────────────────┐\n");
    printf(MARGIN"│ %-35s │ %-36s │\033[42;30m %-40s \033[0m│\n", P->info.username.c_str(), P->info.idTeam.c_str(), P->info.asalUniv.c_str());
    printf(MARGIN"└─────────────────────────────────────┴──────────────────────────────────────┴──────────────────────────────────────────┘\n");
    cout << MARGIN"Masukkan nilai baru untuk data yang diedit (Tekan **Enter** untuk tetap menggunakan nilai lama)" << endl;
    cout << MARGIN"Asal Universitas: ";
    getline(cin, input);
    if (input != "") {
        P->info.asalUniv = input;
    }
}

void editChall(adrChall P) {
    string input;
    cls();
    printHeader();
    printf(MARGIN"┌─────────────────────────────────────┬──────────┬────────────────────────┬──────────────────────────────────────────────┬───────┐\n");
    printf(MARGIN"│\033[42;30m %-35s \033[0m│ %-8s │ %-22s │ %-44s │ %5d │\n", P->info.namaChallenge.c_str(), P->info.idChallenge.c_str(), P->info.kategori.c_str(), P->info.flag.c_str(), P->info.poin);
    printf(MARGIN"└─────────────────────────────────────┴──────────┴────────────────────────┴──────────────────────────────────────────────┴───────┘\n");
    cout << MARGIN"Masukkan nilai baru untuk data yang diedit (Tekan **Enter** untuk tetap menggunakan nilai lama)" << endl;
    cout << MARGIN"Nama Challenge: ";
    getline(cin, input);
    if (input != "") {
        P->info.namaChallenge = input;
    }
    cls();
    printHeader();
    printf(MARGIN"┌─────────────────────────────────────┬──────────┬────────────────────────┬──────────────────────────────────────────────┬───────┐\n");
    printf(MARGIN"│ %-35s │ %-8s │\033[42;30m %-22s \033[0m│ %-44s │ %5d │\n", P->info.namaChallenge.c_str(), P->info.idChallenge.c_str(), P->info.kategori.c_str(), P->info.flag.c_str(), P->info.poin);
    printf(MARGIN"└─────────────────────────────────────┴──────────┴────────────────────────┴──────────────────────────────────────────────┴───────┘\n");
    cout << MARGIN"Masukkan nilai baru untuk data yang diedit (Tekan **Enter** untuk tetap menggunakan nilai lama)" << endl;
    cout << MARGIN"Kategori Challenge: ";
    getline(cin, input);
    if (input != "") {
        P->info.kategori = input;
    }
    cls();
    printHeader();
    printf(MARGIN"┌─────────────────────────────────────┬──────────┬────────────────────────┬──────────────────────────────────────────────┬───────┐\n");
    printf(MARGIN"│ %-35s │ %-8s │ %-22s │\033[42;30m %-44s \033[0m│ %5d │\n", P->info.namaChallenge.c_str(), P->info.idChallenge.c_str(), P->info.kategori.c_str(), P->info.flag.c_str(), P->info.poin);
    printf(MARGIN"└─────────────────────────────────────┴──────────┴────────────────────────┴──────────────────────────────────────────────┴───────┘\n");
    cout << MARGIN"Masukkan nilai baru untuk data yang diedit (Tekan **Enter** untuk tetap menggunakan nilai lama)" << endl;
    cout << MARGIN"Flag Challenge: ";
    getline(cin, input);
    if (input != "") {
        P->info.flag = input;
    }
    cls();
    printHeader();
    printf(MARGIN"┌─────────────────────────────────────┬──────────┬────────────────────────┬──────────────────────────────────────────────┬───────┐\n");
    printf(MARGIN"│ %-35s │ %-8s │ %-22s │ %-44s │\033[42;30m %5d \033[0m│\n", P->info.namaChallenge.c_str(), P->info.idChallenge.c_str(), P->info.kategori.c_str(), P->info.flag.c_str(), P->info.poin);
    printf(MARGIN"└─────────────────────────────────────┴──────────┴────────────────────────┴──────────────────────────────────────────────┴───────┘\n");
    cout << MARGIN"Masukkan nilai baru untuk data yang diedit (Tekan **Enter** untuk tetap menggunakan nilai lama)" << endl;
    cout << MARGIN"Poin Challenge: ";
    getline(cin, input);
    if (input != "") {
        P->info.poin = stoi(input);
    }
}

void editTeam(adrTeam P) {
    string input;
    cls();
    printHeader();
    printf(MARGIN"┌──────────────────────────────────────────────────────────────────────────────┬─────────────────────────────────────────────────┐\n");
    printf(MARGIN"│\033[42;30m %-76s \033[0m│ %-47s │\n", P->info.namaTeam.c_str(), P->info.status.c_str());
    printf(MARGIN"└──────────────────────────────────────────────────────────────────────────────┴─────────────────────────────────────────────────┘\n");
    cout << MARGIN"Masukkan nilai baru untuk data yang diedit (Tekan **Enter** untuk tetap menggunakan nilai lama)" << endl;
    cout << MARGIN"Nama Tim: ";
    getline(cin, input);
    if (input != "") {
        P->info.namaTeam = input;
    }
    cls();
    printHeader();
    printf(MARGIN"┌──────────────────────────────────────────────────────────────────────────────┬─────────────────────────────────────────────────┐\n");
    printf(MARGIN"│ %-76s │\033[42;30m %-47s \033[0m│\n", P->info.namaTeam.c_str(), P->info.status.c_str());
    printf(MARGIN"└──────────────────────────────────────────────────────────────────────────────┴─────────────────────────────────────────────────┘\n");
    cout << MARGIN"Masukkan nilai baru untuk data yang diedit (Tekan **Enter** untuk tetap menggunakan nilai lama)" << endl;
    cout << MARGIN"Status (Active/Disqualified): ";
    getline(cin, input);
    if (input != "") {
        while (input != "Disqualified" && input != "Active") {
            cout << "Tolong masuikkan input yang benar!" << endl;
            cout << "Status (Active/Disqualified): ";
            getline(cin, input);
        }
        P->info.status = input;
    }
}

void solvedChallChecker(CTFData &data) {
    ListRel LR = data.relation;
    ListTeam &LT = data.team;
    adrRel P = LR.first;
    adrTeam Q;
    adrChall R;
    infoChall temp;
    adrChall tempC;
    bool isntThere;
    Q = LT.first;
    while (Q != nullptr) {
        R = Q->info.solvedChallenge.first;
        while (R != nullptr) {
            tempC = R;
            R = R->next;
            deallocateChall(tempC);
        }
        createListChall(Q->info.solvedChallenge);
        Q->info.poin = 0;
        Q = Q->next;
    }
    while (P != nullptr) {
        //cek kalo flagnya bener
        if (P->info.submittedFlag == P->chall->info.flag) {
            // cari user yg solve termasuk ke tim apa
            Q = LT.first;
            while (Q != nullptr) {
                if (Q->info.idTeam == P->user->info.idTeam) {
                    // cek apakah challnya udah kedata atau belom
                    R = Q->info.solvedChallenge.first;
                    isntThere = true;
                    while (R != nullptr && isntThere) {
                        if (P->chall->info.idChallenge == R->info.idChallenge) {
                            //kalo ketemu maka
                            isntThere = P->chall->info.idChallenge != R->info.idChallenge;
                        }else {
                            R = R->next;
                        }
                    }
                    // kalo belom kedata
                    if (isntThere) {
                        temp = P->chall->info;
                        R = allocateChall(temp);
                        insertLastChall(Q->info.solvedChallenge, R);
                        Q->info.poin = Q->info.poin + R->info.poin;
                    }
                    
                }
                Q = Q->next;
            }
        }
        P = P->next;
    }
}

void submitFlag(CTFData &data, string idUser, string idChallenge, infoRel relData) {
    adrChall P;
    adrUser U;
    adrRel Q;
    P = searchChall(data.challenge, idChallenge);
    U = searchUser(data.user, idUser);
    Q = allocateRel(relData, P, U);
    insertLastRel(data.relation, Q);
    cout << MARGIN"The flag successfully submitted! ദ്ദി/ᐠ - ⩊ -マ.ᐟ";
    solvedChallChecker(data);
}

adrTeam getUsersTeam(CTFData data, string idTeam) {
    adrTeam P = data.team.first;
    while (P != nullptr) {
        if (P->info.idTeam == idTeam) {
            return P;
        }
        P = P->next;
    }
    return nullptr;
}


// void submitFlag(CTFData &data, string idUser, string idChallenge, infoRel relData) {
//     adrChall P;
//     adrUser U;
//     adrRel Q;
//     P = searchChall(data.challenge, idChallenge);
//     U = searchUser(data.user, idUser);
//     if (P == nullptr && U == nullptr) {
//         cout << "Failed to submit, challenge & user not found...ᓚ₍ ^. .^₎" << endl;
//     }else if (P == nullptr) {
//         cout << "Failed to submit, challenge not found...ᓚ₍ ^. .^₎" << endl;
//     } else if (U == nullptr) {
//         cout << "Failed to submit, user not found...ᓚ₍ ^. .^₎" << endl;
//     } else {
//         Q = allocateRel(relData, P, U);
//         insertLastRel(data.relation, Q);
//         cout << "The flag successfully submitted! ദ്ദി/ᐠ - ⩊ -マ.ᐟ" << endl;
// }