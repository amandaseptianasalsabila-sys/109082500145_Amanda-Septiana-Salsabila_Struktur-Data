#include "multilist.h"

int main()
{
    listinduk L;
    CreateList(L);
    address P, Prec;
    address_anak A, B;

    cout << "=== 1. INSERT INDUK ===" << endl;
    insertLast(L, alokasi(2));
    insertFirst(L, alokasi(1));
    insertLast(L, alokasi(4));
    Prec = findElm(L, 2);
    insertAfter(L, alokasi(3), Prec);
    cout << "Jumlah induk : " << nbList(L) << endl;
    printInfo(L);

    cout << "\n=== 2. INSERT ANAK ===" << endl;
    P = findElm(L, 1);
    insertLastAnak(P->lanak, alokasiAnak(11));
    insertLastAnak(P->lanak, alokasiAnak(12));
    insertLastAnak(P->lanak, alokasiAnak(13));
    insertAfterAnak(P->lanak, alokasiAnak(14), findElm(P->lanak, 11));
    P = findElm(L, 2);
    insertFirstAnak(P->lanak, alokasiAnak(22));
    insertFirstAnak(P->lanak, alokasiAnak(21));
    P = findElm(L, 3);
    insertLastAnak(P->lanak, alokasiAnak(31));
    insertAfterAnak(P->lanak, alokasiAnak(32), findElm(P->lanak, 31));
    printInfo(L);

    cout << "\n=== 3. PENCARIAN ===" << endl;
    P = findElm(L, 3);
    cout << "Induk 3 : " << (P != Nil ? "ditemukan" : "tidak ditemukan")
         << ", jumlah anak = " << nbListAnak(P->lanak) << endl;
    cout << "Induk 9 : " << (findElm(L, 9) != Nil ? "ditemukan" : "tidak ditemukan") << endl;
    cout << "fFindElm(induk 3) : " << (fFindElm(L, P) ? "ada" : "tidak ada") << endl;
    Prec = findBefore(L, P);
    cout << "Induk sebelum induk 3 : " << Prec->info << endl;
    A = findElm(findElm(L, 1)->lanak, 12);
    cout << "fFindElmanak(anak 12 di induk 1) : "
         << (fFindElmanak(findElm(L, 1)->lanak, A) ? "ada" : "tidak ada") << endl;
    B = findBeforeAnak(findElm(L, 1)->lanak, 12, A);
    cout << "Anak sebelum anak 12 di induk 1 : " << B->info << endl;

    cout << "\n=== 4. DELETE ANAK (induk 1 dan 2) ===" << endl;
    P = findElm(L, 1);
    delLastAnak(P->lanak, A);
    cout << "delLastAnak  : " << A->info << " dihapus" << endl;
    dealokasiAnak(A);
    delFirstAnak(P->lanak, A);
    cout << "delFirstAnak : " << A->info << " dihapus" << endl;
    dealokasiAnak(A);
    delAfterAnak(P->lanak, A, P->lanak.first);
    cout << "delAfterAnak : " << A->info << " dihapus" << endl;
    dealokasiAnak(A);
    delPAnak(findElm(L, 2)->lanak, 22);
    cout << "delPAnak     : anak 22 dihapus dari induk 2" << endl;
    printInfo(L);

    cout << "\n=== 5. DELETE INDUK (anak ikut terhapus) ===" << endl;
    delFirst(L, P);
    cout << "delFirst : induk " << P->info << " dihapus" << endl;
    dealokasi(P);
    delLast(L, P);
    cout << "delLast  : induk " << P->info << " dihapus" << endl;
    dealokasi(P);
    delP(L, 3);
    cout << "delP     : induk 3 dihapus" << endl;
    printInfo(L);

    insertLast(L, alokasi(5));
    delAfter(L, P, findElm(L, 2));
    cout << "delAfter : induk " << P->info << " (setelah induk 2) dihapus" << endl;
    dealokasi(P);
    printInfo(L);

    cout << "\n=== 6. DELETE ALL ===" << endl;
    delAll(L);
    printInfo(L);
    cout << "Jumlah induk : " << nbList(L) << endl;

    return 0;
}