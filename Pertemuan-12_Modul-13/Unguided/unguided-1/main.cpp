#include <iostream>
#include "multilist.h"

using namespace std;

int main() {
    listinduk L;
    CreateList(L);

    cout << "=== 1. INSERT INDUK (First, Last, After) ===" << endl;
    address P1 = alokasi(10);
    address P2 = alokasi(30);
    address P3 = alokasi(20);

    insertFirst(L, P1);
    insertLast(L, P2);
    insertAfter(L, P3, P1);

    cout << "Jumlah Induk: " << nbList(L) << endl;
    printInfo(L);

    cout << "\n=== 2. INSERT ANAK (First, Last, After) ===" << endl;
    address induk10 = findElm(L, 10);
    if (induk10 != Nil) {
        address_anak A1 = alokasiAnak(101);
        address_anak A2 = alokasiAnak(103);
        address_anak A3 = alokasiAnak(102);

        insertFirstAnak(induk10->lanak, A1);
        insertLastAnak(induk10->lanak, A2);
        insertAfterAnak(induk10->lanak, A3, A1);
    }

    address induk30 = findElm(L, 30);
    if (induk30 != Nil) {
        insertLastAnak(induk30->lanak, alokasiAnak(301));
        insertLastAnak(induk30->lanak, alokasiAnak(302));
    }

    printInfo(L);

    cout << "\n=== 3. PENCARIAN (findElm, fFindElm, findBefore) ===" << endl;
    address cariInduk = findElm(L, 20);
    cout << "findElm Induk 20 ditemukan? " << (fFindElm(L, cariInduk) ? "Ya" : "Tidak") << endl;

    address sebelum20 = findBefore(L, cariInduk);
    if (sebelum20 != Nil) {
        cout << "Elemen sebelum Induk 20: " << sebelum20->info << endl;
    }

    address_anak cariAnak = findElm(induk10->lanak, 102);
    cout << "findElm Anak 102 pada Induk 10 ditemukan? " << (fFindElmanak(induk10->lanak, cariAnak) ? "Ya" : "Tidak") << endl;

    address_anak sebelum102 = findBeforeAnak(induk10->lanak, 102, cariAnak);
    if (sebelum102 != Nil) {
        cout << "Elemen sebelum Anak 102: " << sebelum102->info << endl;
    }

    cout << "\n=== 4. DELETE ANAK (delPAnak & delLastAnak) ===" << endl;
    delPAnak(induk10->lanak, 102);
    address_anak hapusAnak;
    delLastAnak(induk30->lanak, hapusAnak);
    if (hapusAnak != Nil) {
        cout << "Anak yang dihapus dengan delLastAnak: " << hapusAnak->info << endl;
        dealokasiAnak(hapusAnak);
    }
    printInfo(L);

    cout << "\n=== 5. DELETE INDUK (delP beserta anak-anaknya) ===" << endl;
    delP(L, 10);
    cout << "Setelah hapus Induk 10:" << endl;
    printInfo(L);

    cout << "\n=== 6. DELETE ALL ===" << endl;
    delAll(L);
    cout << "List kosong? " << (ListEmpty(L) ? "Ya" : "Tidak") << endl;
    printInfo(L);

    return 0;
}