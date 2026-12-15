#include <iostream>
#include "multilist.h"

using namespace std;

int main() {
    listinduk L;
    CreateList(L);

    // 1. Insert elemen induk
    address P1 = alokasi(1);
    address P2 = alokasi(2);
    address P3 = alokasi(3);

    insertFirst(L, P2);
    insertFirst(L, P1);
    insertLast(L, P3);

    // 2. Insert elemen anak ke induk info = 1
    address cari1 = findElm(L, 1);
    if (cari1 != Nil) {
        insertLastAnak(cari1->lanak, alokasiAnak(10));
        insertLastAnak(cari1->lanak, alokasiAnak(20));
        insertFirstAnak(cari1->lanak, alokasiAnak(5));
    }

    // 3. Insert elemen anak ke induk info = 3
    address cari3 = findElm(L, 3);
    if (cari3 != Nil) {
        insertLastAnak(cari3->lanak, alokasiAnak(30));
        insertLastAnak(cari3->lanak, alokasiAnak(40));
    }

    cout << "=== Kondisi Awal ===" << endl;
    cout << "Total induk: " << nbList(L) << endl;
    printInfo(L);

    // 4. Hapus anak info = 20 pada induk info = 1
    if (cari1 != Nil) {
        delPAnak(cari1->lanak, 20);
    }
    cout << "\n=== Setelah hapus anak 20 dari induk 1 ===" << endl;
    printInfo(L);

    // 5. Hapus induk info = 1 (beserta seluruh anaknya)
    delp(L, 1);
    cout << "\n=== Setelah hapus induk 1 ===" << endl;
    printInfo(L);

    // 6. Hapus seluruh list
    delAll(L);
    cout << "\n=== Setelah delAll ===" << endl;
    printInfo(L);

    return 0;
}