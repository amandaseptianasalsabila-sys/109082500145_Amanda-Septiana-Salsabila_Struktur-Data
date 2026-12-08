# <h1 align="center">Laporan Praktikum Modul 10 - TREE (BAGIAN PERTAMA) </h1>
<p align="center">Amanda Septiana Salsabila - 109082500145</p>

## Dasar Teori
Struktur data dapat dibedakan menjadi struktur data linear, seperti list, stack, dan queue, serta struktur data non-linear. Tree atau pohon termasuk struktur data non-linear yang digambarkan sebagai graf tak berarah, terhubung, dan tidak mengandung sirkuit [1][3]. Pada tree hanya terdapat satu node tanpa pendahulu yang disebut akar (root), sedangkan node lainnya hanya memiliki satu node pendahulu [3]. Karena sifat hierarkisnya, operasi pada tree umumnya diimplementasikan dengan fungsi rekursif dan pointer pada bahasa C++ [2][3].

### A. Rekursif<br/>
Rekursif adalah proses pengulangan dengan cara kesamaan-diri, yaitu subprogram yang memanggil dirinya sendiri selama kondisi pemanggilan terpenuhi [3]. Prinsip rekursif berkaitan erat dengan induksi matematika [3]. Contoh klasiknya adalah perhitungan faktorial dan pangkat suatu bilangan [2][3].
1. Kriteria rekursif. Subprogram rekursif harus memiliki kondisi khusus (base case) yang menghentikan pemanggilan, dan pemanggilan diri sendiri dengan parameter yang sesuai ketika kondisi tersebut belum terpenuhi [3].
2. Kekurangan rekursif. Rekursif memerlukan memori lebih banyak untuk menyimpan activation record dan variabel lokal, serta waktu lebih lama untuk menanganinya [3]. Oleh karena itu, rekursif sebaiknya digunakan jika solusi iteratif sulit dilakukan, efisiensinya sudah memadai, atau kejelasan logika lebih diutamakan daripada efisiensi [3].
3. Contoh. Fungsi pangkat didefinisikan sebagai pangkat(x, y) = x * pangkat(x, y-1) dengan kondisi berhenti y = 1. Fungsi faktorial didefinisikan sebagai faktorial(a) = a * faktorial(a-1) dengan kondisi berhenti a = 0 atau a = 1 [3].

### B. Tree dan Binary Tree
Tree memiliki sejumlah terminologi dasar, yaitu parent dan child, path (lintasan), sibling (saudara kandung), degree (jumlah anak suatu node), leaf (node tanpa anak), internal node (node yang memiliki anak), serta height atau kedalaman (jumlah maksimum node pada satu cabang) [1][3].
1. Binary Tree. Binary tree adalah tree yang setiap node-nya memiliki maksimum dua child, yaitu left child dan right child [3].
2. Jenis-jenis binary tree. Jenisnya antara lain complete binary tree, yaitu setiap level terisi penuh kecuali level terakhir. Pada tree ini, untuk node ke-K, left child berada pada indeks 2K, right child pada 2K+1, dan parent pada ⌊K/2⌋. Jenis lainnya adalah extended binary tree (setiap node memiliki 0 atau 2 anak), AVL tree (selisih tinggi subtree kiri dan kanan maksimal 1), dan heap tree yang terdiri atas min heap dan max heap [3].
3. Binary Search Tree (BST). BST adalah binary tree terurut dengan ketentuan bahwa semua left child bernilai lebih kecil dari parent-nya dan semua right child bernilai lebih besar dari parent-nya [3].

### C. Operasi pada Binary Search Tree
1. Insert. Jika nilai yang dimasukkan lebih kecil dari node saat ini, nilai tersebut dimasukkan ke left subtree. Jika lebih besar, nilai dimasukkan ke right subtree. Proses diulang secara rekursif hingga ditemukan posisi kosong (Nil) untuk node baru [3].
2. Search. Pencarian dimulai dari root. Jika nilai yang dicari lebih kecil dari node yang ditunjuk, pointer berpindah ke child kiri, dan jika lebih besar, berpindah ke child kanan. Pencarian berhenti saat nilai ditemukan atau pointer bernilai NULL [3].
3. Delete. Penghapusan leaf tidak memerlukan modifikasi. Node dengan satu child digantikan langsung oleh child-nya. Node dengan dua child digantikan oleh nilai terbesar pada left subtree (most-right) atau nilai terkecil pada right subtree (most-left) [3].
4. Most-left dan Most-right. Most-left adalah node paling kiri yang bernilai terkecil, sedangkan most-right adalah node paling kanan yang bernilai terbesar pada BST [3].

### D. Traversal pada Binary Tree
Traversal adalah proses mengunjungi seluruh node pada tree. Jika R adalah root, T1 adalah subtree kiri, dan T2 adalah subtree kanan, terdapat tiga jenis traversal [3] :
1. Pre-order, dengan urutan kunjungan R, T1, T2.
2. In-order, dengan urutan kunjungan T1, R, T2. Pada BST, traversal ini menghasilkan data yang terurut naik.
3. Post-order, dengan urutan kunjungan T1, T2, R.

## Guided

### 1. Rekursif
### a. rekursif.h
```C++
#ifndef REKURSIF_H
#define REKURSIF_H

//Deklarasi fungsi rekursif pangkat 2.
int pangkat_2(int x);

#endif
```

### b. rekursif.cpp
```C++
#include "rekursif.h"

//Implementasi fungsi rekursif pangkat 2
int pangkat_2(int x) {
    //Kondisi khusus (base case).
    if (x == 0) {
        return 1;
    }
    //Pemanggilan fungsi itu sendiri (recursive case).
    else {
        return 2 * pangkat_2(x - 1);
    }
}
```

### c. main.cpp
```C++
#include <iostream>
#include "rekursif.h"

using namespace std;

int main() {
    int x;

    cout << "Menghitung pangkat 2 secara rekursif" << endl;
    cout << "Masukkan nilai x: ";
    cin >> x;

    if (x < 0) {
        cout << "Nilai x harus lebih besar atau sama dengan 0." << endl;
    } else {
        cout << "2^" << x << " = " << pangkat_2(x) << endl;
    }

    return 0;
}
```
Program ini menghitung nilai pangkat 2 secara rekursif dengan kode yang dipisah menjadi rekursif.h untuk deklarasi, rekursif.cpp untuk implementasi, dan main.cpp sebagai program utama. Fungsi pangkat_2 mengembalikan nilai 1 saat x bernilai 0 sebagai base case, sedangkan untuk x lainnya fungsi mengembalikan 2 dikali pangkat_2(x - 1) hingga mencapai base case. Pada program utama, nilai x dari pengguna divalidasi agar tidak negatif, lalu hasil perhitungannya ditampilkan, misalnya 2^4 = 16.

### 2. Binary Search Tree
### a. bst.h
```C++
#ifndef BST_H
#define BST_H
#define Nil NULL

#include <iostream>
using namespace std;

typedef struct BST *node;

struct BST
{
    int angka;
    node left, right;
};

typedef node BinTree;

bool isEmpty(BinTree tree);
void createTree(BinTree &tree);
node alokasi(int angka);
void dealokasi(node nodeHapus);

void insertNode(BinTree &tree, node nodeBaru);
void searchByData(BinTree tree, int angka);
void preOrder(BinTree tree);
void inOrder(BinTree tree);
void postOrder(BinTree tree);

bool deleteNode(BinTree &tree, int angka);
node mostRight(BinTree tree);
node mostLeft(BinTree tree);
void deleteTree(BinTree &tree);
int size(BinTree tree);
int height(BinTree tree);
#endif
```

### b. bst.cpp
```C++
#include "bst.h"
#include <iostream>

using namespace std;
// NOTE : parameter tree disini maksudnya merujuk ke node; baik itu node root atau node lain dari tree

bool isEmpty(BinTree tree)
{
    if (tree == Nil)
    {
        return true;
    }
    else
    {
        return false;
    }
}

void createTree(BinTree &tree)
{
    tree = Nil;
}

node alokasi(int angkaInput)
{
    node nodeBaru = new BST;
    nodeBaru->angka = angkaInput;
    nodeBaru->left = Nil;
    nodeBaru->right = Nil;
    return nodeBaru;
}

void dealokasi(node nodeHapus)
{
    delete nodeHapus;
}

void insertNode(BinTree &tree, node nodeBaru)
{
    if (tree == Nil)
    {
        tree = nodeBaru;
        cout << "Node " << nodeBaru->angka << " berhasil ditambahkan ke dalam tree!" << endl;
        return;
    }
    else if (nodeBaru->angka < tree->angka)
    {
        insertNode(tree->left, nodeBaru);
    }
    else if (nodeBaru->angka > tree->angka)
    {
        insertNode(tree->right, nodeBaru);
    }
}

void searchByData(BinTree tree, int angkaCari)
{
    if (isEmpty(tree) == true)
    {
        cout << "Tree kosong!" << endl;
    }
    else
    {
        node nodeBantu = tree;
        node parent = Nil;
        bool ketemu = false;
        while (nodeBantu != Nil)
        {
            if (angkaCari < nodeBantu->angka)
            {
                parent = nodeBantu;
                nodeBantu = nodeBantu->left;
            }
            else if (angkaCari > nodeBantu->angka)
            {
                parent = nodeBantu;
                nodeBantu = nodeBantu->right;
            }
            else if (angkaCari == nodeBantu->angka)
            {
                ketemu = true;
                break;
            }
        }
        if (ketemu == false)
        {
            cout << "Data tidak ditemukan" << endl;
        }
        else if (ketemu == true)
        {
            cout << "Data ditemukan didalam tree!" << endl;
            cout << "Data Angka : " << nodeBantu->angka << endl;

            // menampilkan parentnya & pengecekan sibling
            node sibling = Nil;
            if (parent != Nil)
            {
                cout << "Parent : " << parent->angka << endl;
                if (parent->left == nodeBantu)
                {
                    sibling = parent->right;
                }
                else if (parent->right == nodeBantu)
                {
                    sibling = parent->left;
                }
            }
            else
            {
                cout << "Parent : - (node root)" << endl;
            }

            // menampilkan siblingnya
            if (sibling != Nil)
            {
                cout << "Sibling : " << sibling->angka << endl;
            }
            else
            {
                cout << "Sibling : - " << endl;
            }

            // menampilkan childnya
            if (nodeBantu->left != Nil)
            {
                cout << "Child kiri : " << nodeBantu->left->angka << endl;
            }
            else if (nodeBantu->left == Nil)
            {
                cout << "Child kiri : -" << endl;
            }
            if (nodeBantu->right != Nil)
            {
                cout << "Child kanan : " << nodeBantu->right->angka << endl;
            }
            else if (nodeBantu->right == Nil)
            {
                cout << "Child kanan : -" << endl;
            }
        }
    }
}

void preOrder(BinTree tree)
{ // tengah - kiri - kanan atau root - child kiri - child kanan
    if (tree == Nil)
    {
        return;
    }
    cout << tree->angka << " - ";
    preOrder(tree->left);
    preOrder(tree->right);
}

void inOrder(BinTree tree)
{ // kiri - tengah - kanan atau child kiri - root - child kanan
    if (tree == Nil)
    {
        return;
    }
    inOrder(tree->left);
    cout << tree->angka << " - ";
    inOrder(tree->right);
}

void postOrder(BinTree tree)
{ // kiri - kanan - tengah atau child kiri - child kanan - root
    if (tree == Nil)
    {
        return;
    }
    postOrder(tree->left);
    postOrder(tree->right);
    cout << tree->angka << " - ";
}

bool deleteNode(BinTree &tree, int angka)
{
    if (tree == Nil)
    {
        return false; // data tidak ditemukan di subtree ini
    }
    else
    {
        if (angka < tree->angka)
        {
            return deleteNode(tree->left, angka);
        }
        else if (angka > tree->angka)
        {
            return deleteNode(tree->right, angka);
        }
        else
        {
            // jika node yang mau dihapus ditemukan
            // Case 1 : node yang mau dihapus adalah leaf
            if (tree->left == Nil && tree->right == Nil)
            {
                node tmp = tree;
                tree = Nil;
                dealokasi(tmp);
            }
            // Case 2 : node yang mau dihapus hanya punya right child
            else if (tree->left == Nil)
            {
                node tmp = tree;
                tree = tree->right;
                dealokasi(tmp);
            }
            // Case 3 : node yang mau dihapus hanya punya left child
            else if (tree->right == Nil)
            {
                node tmp = tree;
                tree = tree->left;
                dealokasi(tmp);
            }
            // Case 4 : jika node yang mau dihapus punya dua child, maka ambil mostleft dari subtree kanan untuk menggantikan node yang mau dihapus
            else
            {
                // mostleft dari subtree kanan = node successor (node penerus)
                node successor = mostLeft(tree->right);
                // salin data successor ke node saat ini
                tree->angka = successor->angka;
                // hapus successor pada subtree kanan
                return deleteNode(tree->right, successor->angka);
            }
            return true; // berhasil dihapus
        }
    }
}

node mostRight(BinTree tree)
{
    while (tree->right != Nil)
    {
        tree = tree->right;
    }
    return tree;
}

node mostLeft(BinTree tree)
{
    while (tree->left != Nil)
    {
        tree = tree->left;
    }
    return tree;
}

void deleteTree(BinTree &tree)
{
    if (tree == Nil)
    {
        return;
    }
    else
    {
        deleteTree(tree->left);
        deleteTree(tree->right);
        dealokasi(tree);
        tree = Nil;
    }
}

int size(BinTree tree)
{ // mengembalikan jumlah semua node
    if (isEmpty(tree) == true)
    {
        return 0;
    }
    else
    {
        return 1 + size(tree->left) + size(tree->right);
    }
    cout << endl;
}

int height(BinTree tree)
{ // mengembalikan jumlah level tree
    if (isEmpty(tree) == true)
    {
        return -1; // tree kosong jika height = -1
    }
    else
    {
        int hl = height(tree->left);
        int hr = height(tree->right);
        int maxHeight;
        if (hl > hr)
        {
            maxHeight = hl;
        }
        else
        {
            maxHeight = hr;
        }
        return 1 + maxHeight;
    }
    cout << endl;
}
```

### c. main.cpp
```C++
#include <iostream>
#include "bst.h"

using namespace std;

int main()
{
    BinTree tree;
    createTree(tree);

    int pilih, angka;

    do
    {
        cout << "========= MENU BST =========" << endl;
        cout << "1. Insert Node" << endl;
        cout << "2. Delete Node" << endl;
        cout << "3. Search Data" << endl;
        cout << "4. Tampilkan PreOrder" << endl;
        cout << "5. Tampilkan InOrder" << endl;
        cout << "6. Tampilkan PostOrder" << endl;
        cout << "7. Size Tree (jumlah node)" << endl;
        cout << "8. Height Tree (tinggi level)" << endl;
        cout << "9. Tampilkan mostright" << endl;
        cout << "10. Tampilkan mostleft" << endl;
        cout << "11. Delete Seluruh Tree" << endl;
        cout << "0. Keluar" << endl;
        cout << "pilihan anda : ";
        cin >> pilih;
        cout << endl;

        switch (pilih)
        {
        case 1:
            cout << "Masukkan angka: ";
            cin >> angka;
            insertNode(tree, alokasi(angka));
            cout << endl;
            break;

        case 2:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
            }
            else
            {
                cout << "Masukkan angka yang ingin dihapus: ";
                cin >> angka;
                if (deleteNode(tree, angka))
                {
                    cout << "Data " << angka << " berhasil dihapus!" << endl;
                }
                else
                {
                    cout << "Data " << angka << " tidak ditemukan!" << endl;
                }
            }
            cout << endl;
            break;

        case 3:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
            }
            else
            {
                cout << "Masukkan angka yang ingin dicari: ";
                cin >> angka;
                searchByData(tree, angka);
            }
            cout << endl;
            break;

        case 4:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
            }
            else
            {
                cout << "PreOrder : ";
                preOrder(tree);
                cout << endl;
            }
            cout << endl;
            break;

        case 5:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
            }
            else
            {
                cout << "InOrder : ";
                inOrder(tree);
                cout << endl;
            }
            cout << endl;
            break;

        case 6:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
            }
            else
            {
                cout << "PostOrder : ";
                postOrder(tree);
                cout << endl;
            }
            cout << endl;
            break;

        case 7:
            cout << "Size Tree = " << size(tree) << endl;
            cout << endl;
            break;

        case 8:
            cout << "Height Tree = " << height(tree) << endl;
            cout << endl;
            break;

        case 9:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
                cout << endl;
            }
            else
            {
                cout << "Mostright : " << mostRight(tree)->angka << endl;
                cout << endl;
            }
            break;

        case 10:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
                cout << endl;
            }
            else
            {
                cout << "Mostleft : " << mostLeft(tree)->angka << endl;
                cout << endl;
            }
            break;

        case 11:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
            }
            else
            {
                deleteTree(tree);
                cout << "Seluruh tree berhasil dihapus!" << endl;
            }
            cout << endl;
            break;

        case 0:
            cout << "Keluar dari program..." << endl;    
            break;

        default:
            cout << "Pilihan tidak valid!" << endl;
            break;
        }

    } while (pilih != 0);

    return 0;
}
```
Program ini memodelkan Binary Search Tree menggunakan linked list dengan node yang menyimpan data angka beserta pointer left dan right, yang dipisah menjadi bst.h untuk deklarasi, bst.cpp untuk implementasi, dan main.cpp sebagai program utama berbasis menu. Cara kerjanya berfokus pada perbandingan nilai terhadap node saat ini, di mana insertNode secara rekursif menempatkan angka yang lebih kecil ke subtree kiri dan yang lebih besar ke subtree kanan, sedangkan deleteNode menangani kasus leaf, satu child, dan dua child dengan menggantikannya memakai mostLeft dari subtree kanan. Selain itu, terdapat fungsi searchByData untuk menampilkan parent, sibling, dan child dari data yang dicari, traversal preOrder, inOrder, dan postOrder, serta size, height, mostRight, mostLeft, dan deleteTree, yang seluruhnya diuji melalui menu yang dijalankan berulang hingga pengguna memilih keluar.

## Unguided 

### 1. Buatlah ADT Binary Search Tree menggunakan Linked list sebagai berikut di dalam file “bstree.h”:  
```
Type infotype: integer
Type address : pointer to Node 
Type Node: < 
    info : infotype 
    left, right : address 
>
    function alokasi( x : infotype ) → address
procedure insertNode( input/output root :
    address, input x : infotype )
function findNode( x : infotype, root : 
    address ) → address
procedure printInorder( input root : 
    address )
```
### Buatlah implementasi ADT Binary Search Tree pada file “bstree.cpp” dan cobalah hasil implementasi ADT pada file “main.cpp”
```
#include <iostream>
#include "bstree.h"

using namespace std;
int main() {
    cout << "Hello World" << endl;
    address root = Nil;
    insertNode(root,1);
    insertNode(root,2);
    insertNode(root,6);
    insertNode(root,4);
    insertNode(root,5);
    insertNode(root,3);
    insertNode(root,6);
    insertNode(root,7);
    InOrder(root);
    return 0;
}
``` 
### a. Bstree.h
```C++
#ifndef BSTREE_H
#define BSTREE_H

#include <cstddef>
#define Nil NULL

typedef int infotype;
typedef struct Node *address;

struct Node
{
    infotype info;
    address left, right;
};

address alokasi(infotype x);

void insertNode(address &root, infotype x);

address findNode(infotype x, address root);

void printInorder(address root);

#endif
```
### b. Bstree.cpp
```C++
#include <iostream>
#include "bstree.h"

using namespace std;

address alokasi(infotype x)
{
    address p = new Node;
    p->info = x;
    p->left = Nil;
    p->right = Nil;
    return p;
}

void insertNode(address &root, infotype x)
{
    if (root == Nil)
    {
        root = alokasi(x);
    }
    else if (x < root->info)
    {
        insertNode(root->left, x);
    }
    else if (x > root->info)
    {
        insertNode(root->right, x);
    }
}

address findNode(infotype x, address root)
{
    if (root == Nil || root->info == x)
    {
        return root;
    }
    else if (x < root->info)
    {
        return findNode(x, root->left);
    }
    else
    {
        return findNode(x, root->right);
    }
}

void printInorder(address root)
{
    if (root != Nil)
    {
        printInorder(root->left);
        cout << root->info << " - ";
        printInorder(root->right);
    }
}
```
### c. main.cpp
```C++
#include <iostream>
#include "bstree.h"

using namespace std;

int main()
{
    cout << "Hello world!" << endl;
    address root = Nil;
    insertNode(root, 1);
    insertNode(root, 2);
    insertNode(root, 6);
    insertNode(root, 4);
    insertNode(root, 5);
    insertNode(root, 3);
    insertNode(root, 6); 
    insertNode(root, 7);
    printInorder(root);
    cout << endl;

    return 0;
}
```
### Output Unguided 1 :

##### Output 1
![Screenshot Output Unguided 1_1](https://github.com/amandaseptianasalsabila-sys/109082500145_Amanda-Septiana-Salsabila_Struktur-Data/blob/main/Modul%20-%2010/Unguided/Unguided%20-%201/Screenshot%202026-12-08%20130232.png?raw=true)

Program ini memodelkan Binary Search Tree menggunakan linked list dengan node yang menyimpan data info beserta pointer left dan right, yang dipisah menjadi Bstree.h untuk deklarasi, Bstree.cpp untuk implementasi, dan main.cpp sebagai program utama. Fungsi insertNode menempatkan angka yang lebih kecil ke subtree kiri dan yang lebih besar ke subtree kanan secara rekursif (nilai duplikat diabaikan), sedangkan findNode mencari alamat node dan printInorder menampilkan isi tree secara terurut. Pada program utama, angka 1, 2, 6, 4, 5, 3, 6, dan 7 dimasukkan ke dalam tree sehingga menghasilkan keluaran 1 - 2 - 3 - 4 - 5 - 6 - 7 -.

### 2. Buatlah fungsi untuk menghitung jumlah node dengan fungsi berikut.
### ➢ fungsi hitungJumlahNode( root:address ) : integer
###  /* fungsi mengembalikan integer banyak node yang ada di dalam BST*/
### ➢ fungsi hitungTotalInfo( root:address, start:integer ) : integer
### /* fungsi mengembalikan jumlah (total) info dari node-node yang ada di dalam BST*/
### ➢ fungsi hitungKedalaman( root:address, start:integer ) : integer
### /* fungsi rekursif mengembalikan integer kedalaman maksimal dari binary tree */
```C++
int main() {
    cout << "Hello World" << endl;
    address root = Nil;
    insertNode(root,1);
    insertNode(root,2);
    insertNode(root,6);
    insertNode(root,4);
    insertNode(root,5);
    insertNode(root,3);
    insertNode(root,6);
    insertNode(root,7);
    InOrder(root);
    cout<<"\n";
    cout<<"kedalaman : "<<hitungKedalaman(root,0)<<endl;
    cout<<"jumlah Node : "<<hitungNode(root)<<endl;
    cout<<"total : "<<hitungTotal(root)<<endl;
    return 0;
}
```
### a. Bstree.h
```C++
#ifndef BSTREE_H
#define BSTREE_H

#include <cstddef>
#define Nil NULL

typedef int infotype;
typedef struct Node *address;

struct Node
{
    infotype info;
    address left, right;
};

address alokasi(infotype x);

void insertNode(address &root, infotype x);

address findNode(infotype x, address root);

void printInorder(address root);

int hitungJumlahNode(address root);

int hitungTotalInfo(address root, int start);

int hitungKedalaman(address root, int start);

#endif
```
### b. Bstree.cpp
```C++
#include <iostream>
#include "bstree.h"

using namespace std;

address alokasi(infotype x)
{
    address p = new Node;
    p->info = x;
    p->left = Nil;
    p->right = Nil;
    return p;
}

void insertNode(address &root, infotype x)
{
    if (root == Nil)
    {
        root = alokasi(x);
    }
    else if (x < root->info)
    {
        insertNode(root->left, x);
    }
    else if (x > root->info)
    {
        insertNode(root->right, x);
    }
}

address findNode(infotype x, address root)
{
    if (root == Nil || root->info == x)
    {
        return root;
    }
    else if (x < root->info)
    {
        return findNode(x, root->left);
    }
    else
    {
        return findNode(x, root->right);
    }
}

void printInorder(address root)
{
    if (root != Nil)
    {
        printInorder(root->left);
        cout << root->info << " - ";
        printInorder(root->right);
    }
}

int hitungJumlahNode(address root)
{
    if (root == Nil)
    {
        return 0;
    }
    else
    {
        return 1 + hitungJumlahNode(root->left) + hitungJumlahNode(root->right);
    }
}

int hitungTotalInfo(address root, int start)
{
    if (root == Nil)
    {
        return start;
    }
    else
    {
        start = start + root->info;
        start = hitungTotalInfo(root->left, start);
        start = hitungTotalInfo(root->right, start);
        return start;
    }
}

int hitungKedalaman(address root, int start)
{
    if (root == Nil)
    {
        return start;
    }
    else
    {
        int kiri = hitungKedalaman(root->left, start + 1);
        int kanan = hitungKedalaman(root->right, start + 1);
        if (kiri > kanan)
        {
            return kiri;
        }
        else
        {
            return kanan;
        }
    }
}
```
### c. main.cpp
```C++
#include <iostream>
#include "bstree.h"

using namespace std;

int main()
{
    cout << "Hello world!" << endl;
    address root = Nil;
    insertNode(root, 1);
    insertNode(root, 2);
    insertNode(root, 6);
    insertNode(root, 4);
    insertNode(root, 5);
    insertNode(root, 3);
    insertNode(root, 6); 
    insertNode(root, 7);
    printInorder(root);
    cout << "\n";
    cout << "kedalaman : " << hitungKedalaman(root, 0) << endl;
    cout << "jumlah node : " << hitungJumlahNode(root) << endl;
    cout << "total : " << hitungTotalInfo(root, 0) << endl;

    return 0;
}
```
### Output Unguided 2 :

##### Output 1
![Screenshot Output Unguided 2_2](https://github.com/amandaseptianasalsabila-sys/109082500145_Amanda-Septiana-Salsabila_Struktur-Data/blob/main/Modul%20-%2010/Unguided/Unguided%20-%202/Screenshot%202026-12-08%20131203.png?raw=true)

Program ini memperluas Binary Search Tree dari latihan sebelumnya dengan tiga fungsi rekursif, yang dipisah menjadi Bstree.h untuk deklarasi, Bstree.cpp untuk implementasi, dan main.cpp sebagai program utama. Fungsi hitungJumlahNode menghitung banyak node, hitungTotalInfo menjumlahkan seluruh nilai info, dan hitungKedalaman mencari level terdalam dari tree dengan membandingkan cabang kiri dan kanan. Pada program utama, angka 1, 2, 6, 4, 5, 3, 6, dan 7 dimasukkan ke dalam tree sehingga menghasilkan kedalaman 5, jumlah node 7, dan total 28.


### 3. Print tree secara pre-order dan post-order.
### a. Bstree.h
```C++
#ifndef BSTREE_H
#define BSTREE_H

#include <cstddef>
#define Nil NULL

typedef int infotype;
typedef struct Node *address;

struct Node
{
    infotype info;
    address left, right;
};

address alokasi(infotype x);

void insertNode(address &root, infotype x);

address findNode(infotype x, address root);

void printInorder(address root);

int hitungJumlahNode(address root);

int hitungTotalInfo(address root, int start);

int hitungKedalaman(address root, int start);

void printPreorder(address root);

void printPostorder(address root);

#endif
```
### b. Bstree.cpp
```C++
#include <iostream>
#include "bstree.h"

using namespace std;

address alokasi(infotype x)
{
    address p = new Node;
    p->info = x;
    p->left = Nil;
    p->right = Nil;
    return p;
}

void insertNode(address &root, infotype x)
{
    if (root == Nil)
    {
        root = alokasi(x);
    }
    else if (x < root->info)
    {
        insertNode(root->left, x);
    }
    else if (x > root->info)
    {
        insertNode(root->right, x);
    }
}

address findNode(infotype x, address root)
{
    if (root == Nil || root->info == x)
    {
        return root;
    }
    else if (x < root->info)
    {
        return findNode(x, root->left);
    }
    else
    {
        return findNode(x, root->right);
    }
}

void printInorder(address root)
{
    if (root != Nil)
    {
        printInorder(root->left);
        cout << root->info << " - ";
        printInorder(root->right);
    }
}

int hitungJumlahNode(address root)
{
    if (root == Nil)
    {
        return 0;
    }
    else
    {
        return 1 + hitungJumlahNode(root->left) + hitungJumlahNode(root->right);
    }
}

int hitungTotalInfo(address root, int start)
{
    if (root == Nil)
    {
        return start;
    }
    else
    {
        start = start + root->info;
        start = hitungTotalInfo(root->left, start);
        start = hitungTotalInfo(root->right, start);
        return start;
    }
}

int hitungKedalaman(address root, int start)
{
    if (root == Nil)
    {
        return start;
    }
    else
    {
        int kiri = hitungKedalaman(root->left, start + 1);
        int kanan = hitungKedalaman(root->right, start + 1);
        if (kiri > kanan)
        {
            return kiri;
        }
        else
        {
            return kanan;
        }
    }
}

void printPreorder(address root)
{
    if (root != Nil)
    {
        cout << root->info << " - ";
        printPreorder(root->left);
        printPreorder(root->right);
    }
}

void printPostorder(address root)
{
    if (root != Nil)
    {
        printPostorder(root->left);
        printPostorder(root->right);
        cout << root->info << " - ";
    }
}
```
### c. main.cpp
```C++
#include <iostream>
#include "bstree.h"

using namespace std;

int main()
{
    address root = Nil;
    insertNode(root, 6);
    insertNode(root, 4);
    insertNode(root, 7);
    insertNode(root, 2);
    insertNode(root, 5);
    insertNode(root, 1);
    insertNode(root, 3);

    cout << "Pre-order  : ";
    printPreorder(root);
    cout << endl;

    cout << "Post-order : ";
    printPostorder(root);
    cout << endl;

    return 0;
}
```
### Output Unguided 3 :

##### Output 1
![Screenshot Output Unguided 3_3](https://github.com/amandaseptianasalsabila-sys/109082500145_Amanda-Septiana-Salsabila_Struktur-Data/blob/main/Modul%20-%2010/Unguided/Unguided%20-%203/Screenshot%202026-12-08%20131858.png?raw=true)

Program ini melanjutkan Binary Search Tree dari latihan sebelumnya dengan menambahkan dua fungsi traversal rekursif, yang dipisah menjadi Bstree.h untuk deklarasi, Bstree.cpp untuk implementasi, dan main.cpp sebagai program utama. Fungsi printPreorder mencetak node saat ini terlebih dahulu lalu subtree kiri dan kanan, sedangkan printPostorder mencetak subtree kiri dan kanan lebih dulu baru node saat ini. Pada program utama, angka 6, 4, 7, 2, 5, 1, dan 3 dimasukkan ke dalam tree sehingga terbentuk pohon seperti pada Gambar 10-18 dan menghasilkan keluaran pre-order 6 - 4 - 2 - 1 - 3 - 5 - 7 - serta post-order 1 - 3 - 2 - 5 - 4 - 7 - 6 -.

## Kesimpulan
Berdasarkan praktikum Modul 10, dapat disimpulkan bahwa fungsi rekursif adalah cara yang efektif untuk menyelesaikan persoalan berpola seperti perhitungan pangkat, selama memiliki base case yang jelas agar pemanggilan diri berhenti. Konsep ini kemudian diterapkan pada struktur data tree, khususnya Binary Search Tree yang diimplementasikan dengan linked list dan dipisah menjadi file header, implementasi, dan program utama. Pada BST, aturan bahwa nilai yang lebih kecil berada di subtree kiri dan yang lebih besar di subtree kanan membuat operasi insert, search, delete, serta pencarian mostLeft dan mostRight dapat dilakukan dengan efisien dan rekursif. Latihan yang dikerjakan menunjukkan bahwa BST dapat dimanfaatkan untuk menghitung jumlah node, total nilai, dan kedalaman tree, serta ditelusuri dengan tiga jenis traversal, yaitu in-order yang menghasilkan data terurut naik, pre-order yang mengunjungi root lebih dulu, dan post-order yang mengunjungi root paling akhir. Secara keseluruhan, praktikum ini membuktikan bahwa rekursi dan struktur data tree saling melengkapi karena sifat hierarkis tree paling mudah dikelola dengan pemanggilan fungsi rekursif.

## Referensi
[1] Triase. (2020). Diktat Edisi Revisi : STRUKTUR DATA. Medan: UNIVERSITAS ISLAM NEGERI SUMATERA UTARA MEDAN. 
<br>[2] Indahyanti, Uce., Rahmawati, Yunianita. (2020). “BUKU AJAR ALGORITMA DAN PEMROGRAMAN DALAM BAHASA C++”. Sidoarjo: Umsida Press. Diakses pada 10 Maret 2024 melalui https://doi.org/10.21070/2020/978-623-6833-67-4.
<br>[3] Informatics Laboratory, Fakultas Informatika, Telkom University. (t.t.). Modul 10: TREE (BAGIAN PERTAMA). Modul Praktikum Struktur Data.