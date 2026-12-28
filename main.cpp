#include "MLL.h"
#include "utility.h"

int main() {
    CTFData db;
    createListTeam(db.team);
    createListUser(db.user);
    createListChall(db.challenge);
    createListRel(db.relation);
    injectAllData(db);
    cls();
    printHeader();
    dashboard(db);


    return 0;
}
