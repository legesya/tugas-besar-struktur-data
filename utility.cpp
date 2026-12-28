#include "MLL.h"
#include "utility.h"


using namespace std;
// prosedur or fungsi baut tampilan
void showListChall(ListChall L) {
    adrChall P = L.first;
    string x;
    printf(MARGIN"┌──────┬──────────────────────────────┬──────────┬────────────────────────┬──────────────────────────────────────────────┬───────┐\n");
    printf(MARGIN"│ No   │ Nama Challenge               │ ID       │ Kategori               │ Flag                                         │ Poin  │\n");
    printf(MARGIN"├──────┼──────────────────────────────┼──────────┼────────────────────────┼──────────────────────────────────────────────┼───────┤\n");
    int i = 1;
    while (P != nullptr) {
        printf(MARGIN"│ %-4d │ %-28s │ %-8s │ %-22s │ %-44s │ %5d │\n",
            i,
            P->info.namaChallenge.c_str(),
            P->info.idChallenge.c_str(),
            P->info.kategori.c_str(),
            P->info.flag.c_str(),
            P->info.poin
        );
        P = P->next;
        i++;
    }
    printf(MARGIN"└──────┴──────────────────────────────┴──────────┴────────────────────────┴──────────────────────────────────────────────┴───────┘\n");
}

void showListUser(CTFData data) {
    ListUser L = data.user;
    adrUser P = L.first;
    adrTeam Q;
    string x;

    printf(MARGIN"    ┌────────┬──────────────────────────────┬──────────────────────────────────────┬──────────────────────────────────────────┐\n");
    printf(MARGIN"    │ ID     │ Username                     │ Nama Tim                             │ Asal Universitas                         │\n");
    printf(MARGIN"    ├────────┼──────────────────────────────┼──────────────────────────────────────┼──────────────────────────────────────────┤\n");

    int i = 1;
    while (P != nullptr) {
        Q = getUsersTeam(data, P->info.idTeam);
        if (Q == nullptr) {
            Q = new elmTeam;
            Q->info.namaTeam = "[NOT JOIN A TEAM YET]";
        }
        printf(MARGIN"    │ %-6s │ %-28s │ %-36s │ %-40s │\n",
            P->info.idUser.c_str(),
            P->info.username.c_str(),
            Q->info.namaTeam.c_str(),
            P->info.asalUniv.c_str()
        );

        P = P->next;
        i++;
    }

    printf(MARGIN"    └────────┴──────────────────────────────┴──────────────────────────────────────┴──────────────────────────────────────────┘\n");
}

//             printf("│ %-4d │ %-32s │ %-4d%-15s │\n",

void showListTeam(ListTeam L, ListUser LU) {
    adrTeam P = L.first;
    adrUser Q;
    int i = 1;
    int iUser;
    string x;
    string kosong = " ";
    printf(MARGIN"┌────────┬───────────────────────────────────────────────────────────────────────┬─────────────────────────────────────────────────┐\n");
    printf(MARGIN"│ ID     │ Nama Team                                                             │ User                                            │\n");
    printf(MARGIN"├────────┼───────────────────────────────────────────────────────────────────────┼─────────────────────────────────────────────────┤\n");
    
    while (P != nullptr) {
        iUser = 0;
        Q = LU.first;
        printf(MARGIN"│ %-6s │ %-69s │", P->info.idTeam.c_str(), P->info.namaTeam.c_str());
        while (Q != nullptr) { 
            if (Q->info.idTeam == P->info.idTeam) {
                iUser = iUser + 1;
                if (Q->info.idTeam == P->info.idTeam && iUser == 1) {
                    printf(" %-4d%-43s │\n", iUser, Q->info.username.c_str());
                }else if (Q->info.idTeam == P->info.idTeam) {
                    printf(MARGIN"│ %-6s │ %-69s │ %-4d%-43s │\n", kosong.c_str(), kosong.c_str(), iUser, Q->info.username.c_str());
                }
            }
            Q = Q->next;
        }
        if (iUser == 0) {
            printf(" %-19s%-28s │\n", kosong.c_str(), "[EMPTY]");
        }
        if (P->next != nullptr) {
            printf(MARGIN"├────────┼───────────────────────────────────────────────────────────────────────┼─────────────────────────────────────────────────┤\n");
        }

        P = P->next;
        i = i + 1;
    }
    printf(MARGIN"└────────┴───────────────────────────────────────────────────────────────────────┴─────────────────────────────────────────────────┘\n");
}

void showListRel(CTFData data) {
    adrRel P = data.relation.first;
    printf("                    ┌──────────┬──────────────────────────────┬──────────┬────────────────────────┬──────────────────────────────────────────────┬──────────────────────┐\n");
    printf("                    │ ID-Chall │ Nama Challenge               │ ID-User  │ Username               │ Flag                                         │      Submit time     │\n");
    printf("                    ├──────────┼──────────────────────────────┼──────────┼────────────────────────┼──────────────────────────────────────────────┼──────────────────────┤\n");
    while (P != nullptr) {
        printf("                    │ %-8s │ %-28s │ %-8s │ %-22s │ %-44s │ %20s │\n",
            P->chall->info.idChallenge.c_str(),
            P->chall->info.namaChallenge.c_str(),
            P->user->info.idUser.c_str(),
            P->user->info.username.c_str(),
            P->info.submittedFlag.c_str(),
            P->info.submittedTime.c_str()
        );
        P = P->next;
    }
    printf("                    └──────────┴──────────────────────────────┴──────────┴────────────────────────┴──────────────────────────────────────────────┴──────────────────────┘\n");
}




// ==============================================[Interface]==============================================
void cls() {
#ifdef _WIN32
    std::system("cls");
#else
    std::system("clear");
#endif
}

void printHeader() {
    cout << R"(
                                                 ███╗ ██████╗████████╗███████╗              ██████╗  █████╗ ███╗   ██╗███████╗██╗     ███╗
                                                 ██╔╝██╔════╝╚══██╔══╝██╔════╝              ██╔══██╗██╔══██╗████╗  ██║██╔════╝██║     ╚██║
                                                 ██║ ██║        ██║   █████╗      █████╗    ██████╔╝███████║██╔██╗ ██║█████╗  ██║      ██║
                                                 ██║ ██║        ██║   ██╔══╝      ╚════╝    ██╔═══╝ ██╔══██║██║╚██╗██║██╔══╝  ██║      ██║
                                                 ███╗╚██████╗   ██║   ██║                   ██║     ██║  ██║██║ ╚████║███████╗███████╗███║
                                                 ╚══╝ ╚═════╝   ╚═╝   ╚═╝                   ╚═╝     ╚═╝  ╚═╝╚═╝  ╚═══╝╚══════╝╚══════╝╚══╝
)";
    cout << MARGIN"    Made By : [M. Pasya Alfaridzi | 103012530072], [Fairuz Shafani N. | 103012500221], [Nadia Evelyna Cahyarani | 103012500031]" << endl;
    cout << MARGIN"~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n" << endl;
}

void dashboard(CTFData &data) {
    string opsi;
    string x;
    bool status = true;
    while (status) {
        cls();
        printHeader();
        solvedChallChecker(data);
        cout << MARGIN"M.E.O.W.V.I.S. Online! Ready whenever you are ฅ꒰>⩊ oマฅⳊ." << endl;
        cout << MARGIN"[1] Tambah Data" << endl;
        cout << MARGIN"[2] Hapus Data" << endl;
        cout << MARGIN"[3] Edit Data" << endl;
        cout << MARGIN"[4] Cek Scoreboard" << endl;
        cout << MARGIN"[5] Cek List User" << endl;
        cout << MARGIN"[6] Cek List Challenge" << endl;
        cout << MARGIN"[7] Cek List Tim" << endl;
        cout << MARGIN"[8] Cek Log Submit Flag" << endl;
        cout << MARGIN"[9] Play!" << endl;
        cout << MARGIN"[0] Exit" << endl;
        cout << MARGIN"( ・ω・)☞ ";
        cin >> opsi;
        if (opsi == "1") {
            addDataMenu(data);
        } else if (opsi == "2") {
            deleteDataMenu(data);
        } else if (opsi == "3") {
            editDataMenu(data);
        } else if (opsi == "4") {
            cls();
            printHeader();
            cekScoreboard(data);
        } else if (opsi == "5") {
            cls();
            printHeader();
            showListUser(data);
            cout << MARGIN"Kembali?";
            getline(cin, x);
            cin.ignore();
        } else if (opsi == "6") {
            cls();
            printHeader();
            showListChall(data.challenge);
            cout << MARGIN"Kembali?";
            getline(cin, x);
            cin.ignore();
        } else if (opsi == "7") {
            cls();
            printHeader();
            showListTeam(data.team, data.user);
            cout << MARGIN"Kembali?";
            getline(cin, x);
            cin.ignore();
        } else if (opsi == "8") {
            cls();
            printHeader();
            showListRel(data);
            cout << MARGIN"Kembali?";
            getline(cin, x);
            cin.ignore();
        }else if (opsi == "9") {
            playMenu(data);   
        } else if (opsi == "0") {
            status = false;
        } else {
            cout << "Opsi tidak tersedia (=｀ω´=)." << endl;
        }
    }
}

void addDataMenu(CTFData &data) {
    bool status = true;
    string opsiInput;
    infoUser x;
    infoTeam z;
    infoChall y;
    string temp;
    while (status) {
        cls();
        printHeader();
        cout << MARGIN"[1] Tambah Data User" << endl;
        cout << MARGIN"[2] Tambah Data Challenge" << endl;
        cout << MARGIN"[3] Tambah Data Tim" << endl;
        cout << MARGIN"[0] Keluar Menu Tambah Data" << endl;
        cout << MARGIN"( ・ω・)☞ ";
        cin >> opsiInput;
        cin.ignore();
        if (opsiInput == "1") {
            cout << MARGIN"Nama User: ";
            getline(cin, temp);
            x.username = temp;
            cout << MARGIN"ID User: ";
            getline(cin, temp);
            x.idUser = temp;
            cout << MARGIN"ID Tim: ";
            getline(cin, temp);
            x.idTeam = temp;
            cout << MARGIN"Asal Universitas: ";
            getline(cin, x.asalUniv);
            addUser(data.user, x);
        } else if (opsiInput == "2") {
            cout << MARGIN"Nama Challenge: ";
            getline(cin, y.namaChallenge);
            cout << MARGIN"ID Challenge: ";
            getline(cin, y.idChallenge);
            cout << MARGIN"Kategori: ";
            getline(cin, y.kategori);
            cout << MARGIN"Flag: ";
            getline(cin, y.flag);
            cout << MARGIN"Poin: ";
            getline(cin, temp);
            y.poin = stoi(temp);
            addChall(data.challenge, y);
        } else if (opsiInput == "3") {
            cout << MARGIN"Nama Tim: ";
            getline(cin, z.namaTeam);
            cout << MARGIN"ID Tim: ";
            getline(cin, z.idTeam);
            z.status = "Active";
            createListChall(z.solvedChallenge);
            z.poin = 0;
            addTeam(data.team, z);
        } else if (opsiInput == "0") {
            status = false;
        } else {
            cout << MARGIN"Opsi tidak tersedia (=｀ω´=)." << endl;
        }
    }
}

void deleteDataMenu(CTFData &data){
    bool status = true;
    string opsiDelete;
    adrUser P;
    adrChall Q;
    adrTeam R;
    string x;
    while (status){
        cls();
        printHeader();
        cout << MARGIN"[1] Hapus Data User" << endl;
        cout << MARGIN"[2] Hapus Data Challenge" << endl;
        cout << MARGIN"[3] Hapus Data Tim" << endl;
        cout << MARGIN"[0] Keluar Menu Hapus Data" << endl;
        cout << MARGIN"( ・ω・)☞ ";
        cin >> opsiDelete;
        if (opsiDelete == "1"){
            showListUser(data);
            cout << MARGIN"ID User: ";
            cin >> x;
            P = searchUser(data.user, x);
            deleteUser(data, P);
        } else if (opsiDelete == "2"){
            showListChall(data.challenge);
            cout << "ID Challenge: ";
            cin >> x;
            Q = searchChall(data.challenge, x);
            deleteChall(data, Q);
        } else if (opsiDelete == "3"){
            showListTeam(data.team, data.user);
            cout << "ID Tim: ";
            cin >> x;
            R = searchTeam(data.team, x);
            deleteTeam(data, R);
        } else if (opsiDelete == "0"){
            status = false;
        } else {
            cout << "Opsi tidak tersedia (=｀ω´=)." << endl;
        }
    }
}


void editDataMenu(CTFData &data) {
    bool status = true;
    string opsiEdit;
    adrUser P;
    adrTeam Q;
    adrChall R;
    string id;
    while (status) {
        cls();
        printHeader();
        cout << MARGIN"[1] Edit Data User" << endl;
        cout << MARGIN"[2] Edit Data Challenge" << endl;
        cout << MARGIN"[3] Edit Data Tim" << endl;
        cout << MARGIN"[0] Keluar Menu Edit Data" << endl;
        cout << MARGIN"( ・ω・)☞ ";
        cin >> opsiEdit;
        cin.ignore();   
        if (opsiEdit == "1") {
            showListUser(data);
            cout << MARGIN"Masukkan ID" << endl;
            cout << MARGIN"( ・ω・)☞ ";
            cin >> id;
            cin.ignore();   
            P = searchUser(data.user, id);
            if (P != nullptr) {
                editUser(P);
            }
        } else if (opsiEdit == "2") {
            showListChall(data.challenge);
            cout << MARGIN"Masukkan ID" << endl;
            cout << MARGIN"( ・ω・)☞ ";
            cin >> id;
            cin.ignore();   
            R = searchChall(data.challenge, id);
            if (R != nullptr) {
                editChall(R);
            }

        } else if (opsiEdit == "3") {
            showListTeam(data.team, data.user);
            cout << MARGIN"Masukkan ID" << endl;
            cout << MARGIN"( ・ω・)☞ ";
            cin >> id;
            cin.ignore();   
            Q = searchTeam(data.team, id);
            editTeam(Q);
        } else if (opsiEdit == "0") {
            status = false;
        } else {
            cout << MARGIN"Opsi tidak tersedia (=｀ω´=)." << endl;
        }
    }
}

void cekScoreboard(CTFData &data){
    ListTeam LTemp = data.team;
    adrTeam P;
    adrTeam Q, R, highest;
    string x;
    infoTeam temp;
    Q = LTemp.first;
    while (Q != nullptr) {
        highest = Q;
        R = Q->next;
        while (R != nullptr) {
            if (R->info.poin > highest->info.poin) {
                highest = R;
            }
            R = R->next;
        }
            temp = Q->info;
            Q->info = highest->info;
            highest->info = temp;
        Q = Q->next;
    }
    P = LTemp.first;
    printf(MARGIN"┌──────┬───────────────────────────────────────────────────────────────────────────────────────┬─────────────────────────────────┐\n");
    printf(MARGIN"│ No   │ Nama Team                                                                             │ Poin                            │\n");
    printf(MARGIN"├──────┼───────────────────────────────────────────────────────────────────────────────────────┼─────────────────────────────────┤\n");
    int i = 1;
    while (P != nullptr) {
        if (P->info.status == "Active") {
            printf(MARGIN"│ %-4d │ %-85s │ %-31d │\n",
                i,
                P->info.namaTeam.c_str(),
                P->info.poin
            );
            i++;
        }
        P = P->next;
    }
    printf(MARGIN"└──────┴───────────────────────────────────────────────────────────────────────────────────────┴─────────────────────────────────┘\n");
    cout << MARGIN"Kembali?";
    getline(cin, x);
    cin.ignore();
}

void playMenu(CTFData &data) {
    string opsi;
    string idUser, idChall;
    infoRel temp;
    bool status = true;
    while (status) {
        cls();
        printHeader();
        cout << MARGIN"[1] Submit A Flag!" << endl;
        cout << MARGIN"[0] Exit..." << endl;
        cout << MARGIN"( ・ω・)☞ ";
        cin >> opsi;
        cin.ignore();
        if (opsi == "1") {
            cls();
            printHeader();
            showListUser(data);
            showListChall(data.challenge);
            cout << MARGIN"Masukkan ID User : ";
            getline(cin, idUser);
            cout << MARGIN"Masukkan ID Chall : ";
            getline(cin, idChall);
            while (searchUser(data.user, idUser) == nullptr || searchChall(data.challenge, idChall) == nullptr) {
                cls();
                printHeader();
                showListUser(data);
                showListChall(data.challenge);
                cout << MARGIN"\033[41;97m ID User / ID Chall tidak ditemukan ! \033[0m" << endl;
                cout << MARGIN"Silahkan coba lagi... " << endl;
                cout << MARGIN"Masukkan ID User : ";
                getline(cin, idUser);
                cout << MARGIN"Masukkan ID Chall : ";
                getline(cin, idChall);
            }
            cout << MARGIN"Flag : ";
            getline(cin, temp.submittedFlag);
            cout << MARGIN"Submit time (YYYY-MM-DD HH:MM:SS): ";
            getline(cin, temp.submittedTime);
            submitFlag(data, idUser, idChall, temp);
            getline(cin, opsi);
        }else {
            status = false;
        }
    }
}





// ============================================[END-Interface]============================================


// Data Injector 
void injectDataTeam(ListTeam &L, string namaFile) {
    ifstream file(namaFile);
    if (!file.is_open()) {
        cout << "[ERROR] File '" << namaFile << "' tidak ditemukan!" << endl;
        return;
    }

    string baris;
    while (getline(file, baris)) {
        if (!baris.empty() && baris.back() == '\r') {
            baris.pop_back();
        }
        if (baris.empty()) continue;

        stringstream ss(baris);
        infoTeam data;

        getline(ss, data.idTeam, '|');
        getline(ss, data.namaTeam, '|');
        getline(ss, data.status, '|');

        adrTeam P = allocateTeam(data);
        insertLastTeam(L, P);
    }

    file.close();
}

void injectDataUser(ListUser &L, string namaFile) {
    ifstream file(namaFile);
    if (!file.is_open()) {
        cout << "[ERROR] File '" << namaFile << "' tidak ditemukan!" << endl;
        return;
    }

    string baris;
    while (getline(file, baris)) {
        if (!baris.empty() && baris.back() == '\r') {
            baris.pop_back();
        }
        if (baris.empty()) continue;

        stringstream ss(baris);
        infoUser data;

        getline(ss, data.username, '|');
        getline(ss, data.idUser, '|');
        getline(ss, data.idTeam, '|');
        getline(ss, data.asalUniv, '|');

        adrUser P = allocateUser(data);
        insertFirstUser(L, P);
    }

    file.close();
}

void injectDataChall(ListChall &L, string namaFile) {
    ifstream file(namaFile);
    if (!file.is_open()) {
        cout << "[ERROR] File '" << namaFile << "' tidak ditemukan!" << endl;
        return;
    }

    string baris;
    while (getline(file, baris)) {
        if (!baris.empty() && baris.back() == '\r') {
            baris.pop_back();
        }
        if (baris.empty()) continue;

        stringstream ss(baris);
        infoChall data;
        string poinStr;

        getline(ss, data.namaChallenge, '|');
        getline(ss, data.idChallenge, '|');
        getline(ss, data.kategori, '|');
        getline(ss, data.flag, '|');
        getline(ss, poinStr, '|');

        data.poin = stoi(poinStr);

        adrChall P = allocateChall(data);
        insertLastChall(L, P);
    }

    file.close();
}

void injectDataRel(CTFData &data, string namaFile) {
    ifstream file(namaFile);
    if (!file.is_open()) {
        cout << "[ERROR] File '" << namaFile << "' tidak ditemukan!" << endl;
        return;
    }

    string baris;
    while (getline(file, baris)) {
        if (!baris.empty() && baris.back() == '\r') {
            baris.pop_back();
        }
        if (baris.empty()) continue;

        stringstream ss(baris);
        string idUser, idChall;
        infoRel relData;

        getline(ss, idUser, '|');
        getline(ss, idChall, '|');
        getline(ss, relData.submittedTime, '|');
        getline(ss, relData.submittedFlag, '|');

        adrUser U = searchUser(data.user, idUser);
        adrChall C = searchChall(data.challenge, idChall);

        // Buat relasi hanya jika user dan challenge ditemukan
        if (U != nullptr && C != nullptr) {
            adrRel R = allocateRel(relData, C, U);
            insertLastRel(data.relation, R);
        }
    }

    file.close();
    solvedChallChecker(data);
}

void injectAllData(CTFData &data) {
    // Urutan wajib: Team, User, dan Challenge harus masuk sebelum Relation
    injectDataTeam(data.team, "data/teams.txt");
    injectDataUser(data.user, "data/users.txt");
    injectDataChall(data.challenge, "data/challenges.txt");
    injectDataRel(data, "data/relations.txt");
}