#include "multilist.h"

int main() {
    listinduk L;
    address P1 = Nil;
    address P2 = Nil;
    address_anak A1 = Nil;
    CreateList(L);

    cout << "coba insert first, last, dan after induk" << endl;
    P1 = alokasi(2);
    insertFirst(L, P1);
    P1 = alokasi(4);
    insertLast(L, P1);
    P1 = alokasi(1);
    insertFirst(L, P1);
    P1 = findElm(L, 2);
    P2 = alokasi(3);
    insertAfter(L, P2, P1);
    printInfo(L);
    cout << "jumlah induk : " << nbList(L) << endl;

    cout << endl << "coba insert first, last, dan after anak" << endl;
    P1 = findElm(L, 1);
    insertLastAnak(P1->lanak, alokasiAnak(11));
    insertLastAnak(P1->lanak, alokasiAnak(13));
    insertFirstAnak(P1->lanak, alokasiAnak(10));
    A1 = findElm(P1->lanak, 11);
    insertAfterAnak(P1->lanak, alokasiAnak(12), A1);

    P1 = findElm(L, 2);
    insertLastAnak(P1->lanak, alokasiAnak(21));
    insertLastAnak(P1->lanak, alokasiAnak(22));

    P1 = findElm(L, 3);
    insertFirstAnak(P1->lanak, alokasiAnak(31));
    printInfo(L);
    cout << "jumlah anak induk 1 : " << nbListAnak(findElm(L, 1)->lanak) << endl;

    cout << endl << "coba find" << endl;
    P1 = findElm(L, 3);
    if (P1 != Nil)
        cout << "induk 3 ditemukan" << endl;
    if (findElm(L, 9) == Nil)
        cout << "induk 9 tidak ditemukan" << endl;
    P2 = findBefore(L, P1);
    cout << "sebelum induk 3 adalah induk " << P2->info << endl;
    A1 = findElm(findElm(L, 1)->lanak, 12);
    cout << "sebelum anak 12 adalah anak "
         << findBeforeAnak(findElm(L, 1)->lanak, 12, A1)->info << endl;

    cout << endl << "coba delete anak" << endl;
    P1 = findElm(L, 1);
    delFirstAnak(P1->lanak, A1);
    dealokasiAnak(A1);
    delLastAnak(P1->lanak, A1);
    dealokasiAnak(A1);
    delAfterAnak(P1->lanak, A1, P1->lanak.first);
    dealokasiAnak(A1);
    delPAnak(findElm(L, 2)->lanak, 21);
    printInfo(L);

    cout << endl << "coba delete induk (anak ikut terhapus)" << endl;
    delFirst(L, P1);
    dealokasi(P1);
    delLast(L, P1);
    dealokasi(P1);
    delP(L, 3);
    printInfo(L);

    cout << endl << "coba delete all" << endl;
    delAll(L);
    printInfo(L);
    return 0;
}