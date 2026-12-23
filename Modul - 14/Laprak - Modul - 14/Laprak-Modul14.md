# <h1 align="center">Laporan Praktikum Modul 14 - GRAPH </h1>
<p align="center">Amanda Septiana Salsabila - 109082500145</p>

## Dasar Teori
Graph merupakan himpunan tidak kosong dari node (vertex) dan garis penghubung (edge) [1]. Contoh sederhananya adalah tempat kost dan Common Lab sebagai node, dengan jalan yang menghubungkan keduanya sebagai edge [1]. Dalam praktikum ini, graph direpresentasikan dengan multilist karena sifat list yang dinamis, sehingga data yang ditangani juga bersifat dinamis [1].

### A. Jenis-Jenis Graph<br/>
### 1. Graph Berarah (Directed Graph)
Pada graph berarah, tiap node memiliki edge yang punya arah, yaitu ke mana node tersebut dihubungkan [1]. Jika node A terhubung dengan node B, belum tentu node B terhubung dengan node A [1]. Representasinya sama dengan graph tidak berarah, hanya saja pada graph tidak berarah hubungan A dan B otomatis berlaku bolak-balik [1].
### 2. Graph Tidak Berarah (Undirected Graph)
Pada graph tidak berarah, tiap node memiliki edge yang dihubungkan ke node lain tanpa arah [1]. Edge dapat diberi beban atau nilai, misalnya panjang atau biaya transportasi [1]. Node A dikatakan bertetangga dengan node B jika keduanya dihubungkan langsung oleh sebuah edge [1]. Informasi ketetanggaan ini dibutuhkan untuk proses seperti mencari lintasan terpendek dan mengubah graph menjadi tree [1].

### B. Representasi Graph
Graph dapat direpresentasikan dengan matriks ketetanggaan (adjacency matrix) berukuran n × n, dengan n adalah jumlah node [1]. Implementasinya dapat berupa array dua dimensi atau multi linked list [1].
### 1. Array Dua Dimensi
Setiap sel pada matriks menyatakan keterhubungan antar node, dengan nilai 1 berarti bertetangga dan 0 berarti tidak bertetangga [1].
### 2. Multi Linked List
Pada multilist, node induk berisi informasi node, sedangkan node anak berisi informasi node tujuan dan bobot edge [1]. Karena representasinya memakai multilist, primitif-primitif graph sama dengan primitif pada multilist, sehingga ADT graph dapat memanfaatkan ADT multilist yang sudah dibuat [1].
### 3. Struktur Data Graph
Struktur data graph terdiri dari ElmNode yang menyimpan info, visited, firstEdge, dan Next; ElmEdge yang menyimpan Node tujuan dan Next; serta Graph yang menyimpan first, yaitu node pertama [1].

### C. Penelusuran Graph
### 1. Breadth First Search (BFS)
BFS bekerja dengan mengunjungi root (depth 0), kemudian depth 1, 2, dan seterusnya, dengan kunjungan pada tiap level dimulai dari kiri ke kanan [1]. Algoritmanya memakai queue dan penanda visited agar node yang sama tidak dikunjungi dua kali [1].
### 2. Depth First Search (DFS)
DFS bekerja dengan mengunjungi root, kemudian menelusuri subtree node tersebut secara rekursif [1]. Algoritmanya memakai stack, atau dapat dikerjakan secara rekursif yang memanfaatkan call stack, bersama penanda visited [1].
### 3. Topological Sort
Topological sort bertujuan mengubah elemen yang terurut parsial menjadi terurut linear, misalnya prasyarat mata kuliah atau urutan pekerjaan dalam proyek [1]. Prosesnya adalah memilih node yang tidak memiliki predecessor, menghapusnya dari himpunan dan memasukkannya ke list hasil, lalu mengulanginya sampai himpunan kosong [1]. Jika tidak ada node tanpa predecessor, graph akan looping [1]. Satu urutan parsial dapat menghasilkan banyak urutan linear yang mungkin [1].

## Guided

### 1. Graph
### a. graph.h
```C++
#ifndef GRAPH_H
#define GRAPH_H
#include <iostream>

using namespace std;

typedef char infoGraph;
typedef struct ElmNode *adrNode;
typedef struct ElmEdge *adrEdge;

struct ElmNode
{
    infoGraph info;
    int visited;
    adrEdge firstEdge;
    adrNode Next;
};

struct ElmEdge
{
    adrNode Node;
    adrEdge Next;
};

struct Graph
{
    adrNode First;
};

void CreateGraph(Graph &G);
adrNode AlokasiNode(infoGraph data);
adrEdge AlokasiEdge(adrNode nodeTujuan);
void InsertNode(Graph &G, infoGraph data);
adrNode FindNode(Graph G, infoGraph data);
void ConnectNode(Graph &G, infoGraph info1, infoGraph info2);
void DisconnectNode(adrNode Node1, adrNode Node2);
void DeleteNode(Graph &G, infoGraph X);
void PrintInfoGraph(Graph G);
void ResetVisited(Graph &G);
void PrintBFS(Graph G, infoGraph StartInfo);
void PrintDFS(Graph G, infoGraph StartInfo);

#endif
```

### b. graph.cpp
```C++
#include "graph.h"
#include <iostream>
#include <queue> //library queue untuk BFS
#include <stack> //library stack untuk DFS

using namespace std;

// prosedur untuk mengeset first dari graph sebagai NULL
void CreateGraph(Graph &G)
{
    G.First = NULL;
}

// alokasi Node baru
adrNode AlokasiNode(infoGraph data)
{
    adrNode nodeBaru = new ElmNode;
    nodeBaru->info = data;
    nodeBaru->visited = 0; // isinya 0/1
    nodeBaru->firstEdge = NULL;
    nodeBaru->Next = NULL;
    return nodeBaru;
}

// alokasi Edge baru
adrEdge AlokasiEdge(adrNode nodeTujuan)
{
    adrEdge edgeBaru = new ElmEdge;
    edgeBaru->Node = nodeTujuan;
    edgeBaru->Next = NULL;
    return edgeBaru;
}

// Menambahkan Node ke dalam Graph
void InsertNode(Graph &G, infoGraph data)
{
    adrNode nodeBaru = AlokasiNode(data);
    if (G.First == NULL)
    {
        G.First = nodeBaru;
    }
    else
    {
        // konsepnya insert last
        adrNode nodeBantu = G.First;
        while (nodeBantu->Next != NULL)
        {
            nodeBantu = nodeBantu->Next;
        }
        nodeBantu->Next = nodeBaru;
    }
}

// function untuk mencari alamat Node berdasarkan infonya
adrNode FindNode(Graph G, infoGraph data)
{
    adrNode nodeBantu = G.First;
    while (nodeBantu != NULL)
    {
        if (nodeBantu->info == data)
        {
            return nodeBantu;
        }
        nodeBantu = nodeBantu->Next;
    }
    return NULL;
}

// prosedur untuk menghubungkan dua Node (Undirected Graph)
void ConnectNode(Graph &G, infoGraph info1, infoGraph info2)
{
    adrNode node1 = FindNode(G, info1);
    adrNode node2 = FindNode(G, info2);

    if (node1 != NULL && node2 != NULL)
    {
        // Hubungkan node1 ke node2
        adrEdge Edge1 = AlokasiEdge(node2);
        Edge1->Next = node1->firstEdge; // Insert First pada list edge
        node1->firstEdge = Edge1;

        // Hubungkan node2 ke node1 (Karena Undirected/Bolak-balik)
        adrEdge Edge2 = AlokasiEdge(node1);
        Edge2->Next = node2->firstEdge;
        node2->firstEdge = Edge2;
    }
    else
    {
        cout << "Node tidak ditemukan!" << endl;
    }
}

// prosedur untuk memutuskan hubungan dua node
void DisconnectNode(adrNode node1, adrNode node2)
{
    if (node1 != NULL && node2 != NULL)
    {
        adrEdge edgeBantu = node1->firstEdge;
        adrEdge PrevE = NULL;

        // Cari edge yang mengarah ke node2 di dalam list milik node1
        while (edgeBantu != NULL && edgeBantu->Node != node2)
        {
            PrevE = edgeBantu;
            edgeBantu = edgeBantu->Next;
        }

        if (edgeBantu != NULL)
        { // jika Edge ditemukan
            if (PrevE == NULL)
            {
                // Hapus edge pertama
                node1->firstEdge = edgeBantu->Next;
            }
            else
            {
                // Hapus edge di tengah/akhir
                PrevE->Next = edgeBantu->Next;
            }
            delete edgeBantu;
        }
    }
}

// prosedur untuk menghapus Node X beserta semua edge yang berhubungan dengannya
void DeleteNode(Graph &G, infoGraph X)
{
    // 1. Cari Node yang akan dihapus (nodeHapus)
    adrNode nodeHapus = FindNode(G, X);
    if (nodeHapus == NULL)
    {
        cout << "Node tidak ditemukan." << endl;
        return;
    }

    // 2. Hapus semua Edge yang MENGARAH ke nodeHapus (Incoming Edges)
    // cek setiap node di graph, apakah punya edge ke nodeHapus
    adrNode nodeLainnya = G.First;
    while (nodeLainnya != NULL)
    {
        DisconnectNode(nodeLainnya, nodeHapus); // putus hubungan nodeLainnya ke nodeHapus
        nodeLainnya = nodeLainnya->Next;
    }

    // 3. Hapus semua Edge yang KELUAR dari nodeHapus (Outgoing Edges)
    // Deallokasi list edge milik nodeHapus
    adrEdge edgeBantu = nodeHapus->firstEdge;
    while (edgeBantu != NULL)
    {
        adrEdge tempE = edgeBantu;
        edgeBantu = edgeBantu->Next;
        delete tempE;
    }
    nodeHapus->firstEdge = NULL;

    // 4. Hapus nodeHapus dari List Utama Graph
    if (G.First == nodeHapus)
    {
        // jika nodeHapus di awal
        G.First = nodeHapus->Next;
    }
    else
    {
        // jika nodeHapus di tengah/akhir
        adrNode nodeBantu = G.First;
        while (nodeBantu->Next != nodeHapus)
        {
            nodeBantu = nodeBantu->Next;
        }
        nodeBantu->Next = nodeHapus->Next;
    }

    // 5. delete nodeHapus
    delete nodeHapus;
}

// Menampilkan isi Graph (Adjacency List)
void PrintInfoGraph(Graph G)
{
    adrNode nodeBantu = G.First;
    while (nodeBantu != NULL)
    {
        cout << "Node " << nodeBantu->info << " terhubung ke: ";
        adrEdge edgeBantu = nodeBantu->firstEdge;
        while (edgeBantu != NULL)
        {
            cout << edgeBantu->Node->info << " "; // Akses info dari node tujuan
            edgeBantu = edgeBantu->Next;
        }
        cout << endl;
        nodeBantu = nodeBantu->Next;
    }
}

// Reset status visited sebelum traversal
void ResetVisited(Graph &G)
{
    adrNode nodeReset = G.First;
    while (nodeReset != NULL)
    {
        nodeReset->visited = 0;
        nodeReset = nodeReset->Next;
    }
}

// traversal Breadth First Search / BFS (Menggunakan Queue)
void PrintBFS(Graph G, infoGraph StartInfo)
{
    ResetVisited(G);
    adrNode StartNode = FindNode(G, StartInfo);

    if (StartNode == NULL)
        return;

    queue<adrNode> Qyu;

    // Enqueue start
    Qyu.push(StartNode);
    StartNode->visited = 1;

    cout << "BFS Traversal: ";
    while (!Qyu.empty())
    {
        adrNode nodeBantu = Qyu.front();
        Qyu.pop();
        cout << nodeBantu->info << " - ";

        // Cek semua tetangga atau edge nya
        adrEdge edgeBantu = nodeBantu->firstEdge;
        while (edgeBantu != NULL)
        {
            if (edgeBantu->Node->visited == 0)
            {
                edgeBantu->Node->visited = 1;
                Qyu.push(edgeBantu->Node);
            }
            edgeBantu = edgeBantu->Next;
        }
    }
    cout << endl;
}

// Traversal Depth First Search / DFS (Menggunakan Stack)
void PrintDFS(Graph G, infoGraph StartInfo)
{
    ResetVisited(G);
    adrNode StartNode = FindNode(G, StartInfo);

    if (StartNode == NULL)
        return;

    stack<adrNode> Stak;

    Stak.push(StartNode);

    cout << "DFS Traversal: ";
    while (!Stak.empty())
    {
        adrNode nodeBantu = Stak.top();
        Stak.pop();

        if (nodeBantu->visited == 0)
        {
            nodeBantu->visited = 1;
            cout << nodeBantu->info << " - ";

            // masukkan tetangga ke stack
            adrEdge edgeBantu = nodeBantu->firstEdge;
            while (edgeBantu != NULL)
            {
                if (edgeBantu->Node->visited == 0)
                {
                    Stak.push(edgeBantu->Node);
                }
                edgeBantu = edgeBantu->Next;
            }
        }
    }
    cout << endl;
}
```

### c. main.cpp
```C++
#include "graph.h"
#include <iostream>
#include <queue>
#include <stack>
using namespace std;

int main()
{
    Graph G;
    CreateGraph(G);

    InsertNode(G, 'A');
    InsertNode(G, 'B');
    InsertNode(G, 'C');
    InsertNode(G, 'D');
    InsertNode(G, 'E');
    InsertNode(G, 'F');

    // Hubungkan antar node
    ConnectNode(G, 'A', 'B');
    ConnectNode(G, 'A', 'D');
    ConnectNode(G, 'B', 'C');
    ConnectNode(G, 'D', 'C');
    ConnectNode(G, 'B', 'E');
    ConnectNode(G, 'C', 'E');
    ConnectNode(G, 'C', 'F');
    ConnectNode(G, 'E', 'F');

    cout << "=== REPRESENTASI ADJACENCY LIST ===" << endl;
    PrintInfoGraph(G);
    cout << endl;

    cout << "=== HASIL TRAVERSAL ==" << endl;
    PrintBFS(G, 'A');
    PrintDFS(G, 'A');
    cout << endl;

    cout << "=== HAPUS NODE E ===" << endl;
    DeleteNode(G, 'E');
    if (FindNode(G, 'E') == NULL)
    {
        cout << "Node E berhasil terhapus" << endl;
    }
    else
    {
        cout << "Node E tidak berhasil terhapus" << endl;
    }
    cout << endl;

    cout << "=== REPRESENTASI ADJACENCY LIST ===" << endl;
    PrintInfoGraph(G);
    cout << endl;

    cout << "=== HASIL TRAVERSAL ===" << endl;
    PrintBFS(G, 'A');
    PrintDFS(G, 'A');
    return 0;
}
```
Program ini memodelkan graph tidak berarah menggunakan representasi multilist (adjacency list) dengan informasi node bertipe karakter, di mana setiap node menyimpan penanda visited dan penunjuk ke edge pertamanya, sedangkan setiap edge menyimpan alamat node tujuan. Cara kerjanya berfokus pada InsertNode yang menyisipkan node di akhir list dan ConnectNode yang membuat dua edge sekaligus secara bolak-balik, ditambah DisconnectNode dan DeleteNode untuk memutus edge dan menghapus node beserta edge-nya, serta PrintBFS dengan queue dan PrintDFS dengan stack untuk menelusuri graph, yang seluruhnya diuji pada program utama melalui pembuatan node A sampai F, penghubungan edge, penampilan hasil traversal, dan penghapusan node E.


## Unguided 

### 1. Buatlah ADT Graph tidak berarah file “graph.h”: 
```
Type infoGraph: char 
Type adrNode : pointer to ElmNode 
Type adrEdge : pointer to ElmNode 
Type ElmNode  < 
    info : infoGraph 
    visited : integer 
    firstEdge : adrEdge 
    Next : adrNode 
> 
Type ElmEdge  < 
    Node : adrNode 
    Next : adrEdge 
> 
Type Graph  < 
    first : adrNode 
> 
procedure CreateGraph (input/output G : Graph) 
procedure InsertNode (input/output G : Graph,  input X : infotype) 
procedure ConnectNode (input/output N1, N2 : adrNode) 
procedure PrintInfoGraph (input G : Graph) 
```
### Buatlah implementasi ADT Graph pada file “graph.cpp” dan cobalah hasil implementasi ADT pada file “main.cpp”.

### a. graph.h
```C++
#ifndef GRAPH_H
#define GRAPH_H
#include <iostream>

using namespace std;

typedef char infoGraph;
typedef struct ElmNode *adrNode;
typedef struct ElmEdge *adrEdge;

struct ElmNode
{
    infoGraph info;
    int visited;
    adrEdge firstEdge;
    adrNode Next;
};

struct ElmEdge
{
    adrNode Node;
    adrEdge Next;
};

struct Graph
{
    adrNode first;
};

void CreateGraph(Graph &G);
void InsertNode(Graph &G, infoGraph X);
adrNode FindNode(Graph G, infoGraph X);
void ConnectNode(adrNode N1, adrNode N2);
void PrintInfoGraph(Graph G);

#endif
```
### b. graph.cpp
```C++
#include "graph.h"

void CreateGraph(Graph &G)
{
    G.first = NULL;
}

void InsertNode(Graph &G, infoGraph X)
{
    adrNode nodeBaru = new ElmNode;
    nodeBaru->info = X;
    nodeBaru->visited = 0;
    nodeBaru->firstEdge = NULL;
    nodeBaru->Next = NULL;

    if (G.first == NULL)
    {
        G.first = nodeBaru;
    }
    else
    {
        adrNode nodeBantu = G.first;
        while (nodeBantu->Next != NULL)
        {
            nodeBantu = nodeBantu->Next;
        }
        nodeBantu->Next = nodeBaru;
    }
}

adrNode FindNode(Graph G, infoGraph X)
{
    adrNode nodeBantu = G.first;
    while (nodeBantu != NULL)
    {
        if (nodeBantu->info == X)
        {
            return nodeBantu;
        }
        nodeBantu = nodeBantu->Next;
    }
    return NULL;
}

void TambahEdge(adrNode asal, adrNode tujuan)
{
    adrEdge edgeBaru = new ElmEdge;
    edgeBaru->Node = tujuan;
    edgeBaru->Next = NULL;

    if (asal->firstEdge == NULL)
    {
        asal->firstEdge = edgeBaru;
    }
    else
    {
        adrEdge edgeBantu = asal->firstEdge;
        while (edgeBantu->Next != NULL)
        {
            edgeBantu = edgeBantu->Next;
        }
        edgeBantu->Next = edgeBaru;
    }
}

void ConnectNode(adrNode N1, adrNode N2)
{
    if (N1 != NULL && N2 != NULL)
    {
        TambahEdge(N1, N2);
        TambahEdge(N2, N1);
    }
    else
    {
        cout << "Node tidak ditemukan!" << endl;
    }
}

void PrintInfoGraph(Graph G)
{
    adrNode nodeBantu = G.first;
    while (nodeBantu != NULL)
    {
        cout << "Node " << nodeBantu->info << " terhubung ke: ";
        adrEdge edgeBantu = nodeBantu->firstEdge;
        while (edgeBantu != NULL)
        {
            cout << edgeBantu->Node->info << " ";
            edgeBantu = edgeBantu->Next;
        }
        cout << endl;
        nodeBantu = nodeBantu->Next;
    }
}
```
### c. main.cpp
```C++
#include "graph.h"

int main()
{
    Graph G;
    CreateGraph(G);

    for (char c = 'A'; c <= 'H'; c++)
    {
        InsertNode(G, c);
    }

    ConnectNode(FindNode(G, 'A'), FindNode(G, 'B'));
    ConnectNode(FindNode(G, 'A'), FindNode(G, 'C'));
    ConnectNode(FindNode(G, 'B'), FindNode(G, 'D'));
    ConnectNode(FindNode(G, 'B'), FindNode(G, 'E'));
    ConnectNode(FindNode(G, 'C'), FindNode(G, 'F'));
    ConnectNode(FindNode(G, 'C'), FindNode(G, 'G'));
    ConnectNode(FindNode(G, 'D'), FindNode(G, 'H'));
    ConnectNode(FindNode(G, 'E'), FindNode(G, 'H'));
    ConnectNode(FindNode(G, 'F'), FindNode(G, 'H'));
    ConnectNode(FindNode(G, 'G'), FindNode(G, 'H'));

    cout << "=== REPRESENTASI ADJACENCY LIST ===" << endl;
    PrintInfoGraph(G);

    return 0;
}
```
### Output Unguided 1 :

##### Output 1
![Screenshot Output Unguided 1_1](https://github.com/amandaseptianasalsabila-sys/109082500145_Amanda-Septiana-Salsabila_Struktur-Data/blob/main/Modul%20-%2014/Unguided/Unguided%20-%201/Screenshot%202026-12-23%20094846.png?raw=true)

Program ini memodelkan graph tidak berarah menggunakan representasi multilist (adjacency list) dengan informasi node bertipe karakter, di mana InsertNode menyisipkan node di akhir list dan FindNode mencari alamat node berdasarkan infonya. Fungsi ConnectNode menerima dua alamat node lalu memanggil TambahEdge dua kali agar hubungan berlaku bolak-balik, sedangkan PrintInfoGraph menampilkan setiap node beserta tetangganya, yang seluruhnya diuji pada program utama melalui pembuatan node A sampai H dan penghubungan sepuluh edge sesuai Gambar 14-14.

### 2. Buatlah prosedur untuk menampilkan hasil penelusuran DFS.  
### prosedur PrintDFS (Graph G, adrNode N); 

### a. graph.h
```C++
#ifndef GRAPH_H
#define GRAPH_H
#include <iostream>

using namespace std;

typedef char infoGraph;
typedef struct ElmNode *adrNode;
typedef struct ElmEdge *adrEdge;

struct ElmNode
{
    infoGraph info;
    int visited;
    adrEdge firstEdge;
    adrNode Next;
};

struct ElmEdge
{
    adrNode Node;
    adrEdge Next;
};

struct Graph
{
    adrNode first;
};

void CreateGraph(Graph &G);
void InsertNode(Graph &G, infoGraph X);
adrNode FindNode(Graph G, infoGraph X);
void ConnectNode(adrNode N1, adrNode N2);
void PrintInfoGraph(Graph G);
void ResetVisited(Graph G);
void DFS(adrNode N);
void PrintDFS(Graph G, adrNode N);

#endif
```
### b. graph.cpp
```C++
#include "graph.h"

void CreateGraph(Graph &G)
{
    G.first = NULL;
}

void InsertNode(Graph &G, infoGraph X)
{
    adrNode nodeBaru = new ElmNode;
    nodeBaru->info = X;
    nodeBaru->visited = 0;
    nodeBaru->firstEdge = NULL;
    nodeBaru->Next = NULL;

    if (G.first == NULL)
    {
        G.first = nodeBaru;
    }
    else
    {
        adrNode nodeBantu = G.first;
        while (nodeBantu->Next != NULL)
        {
            nodeBantu = nodeBantu->Next;
        }
        nodeBantu->Next = nodeBaru;
    }
}

adrNode FindNode(Graph G, infoGraph X)
{
    adrNode nodeBantu = G.first;
    while (nodeBantu != NULL)
    {
        if (nodeBantu->info == X)
        {
            return nodeBantu;
        }
        nodeBantu = nodeBantu->Next;
    }
    return NULL;
}

void TambahEdge(adrNode asal, adrNode tujuan)
{
    adrEdge edgeBaru = new ElmEdge;
    edgeBaru->Node = tujuan;
    edgeBaru->Next = NULL;

    if (asal->firstEdge == NULL)
    {
        asal->firstEdge = edgeBaru;
    }
    else
    {
        adrEdge edgeBantu = asal->firstEdge;
        while (edgeBantu->Next != NULL)
        {
            edgeBantu = edgeBantu->Next;
        }
        edgeBantu->Next = edgeBaru;
    }
}

void ConnectNode(adrNode N1, adrNode N2)
{
    if (N1 != NULL && N2 != NULL)
    {
        TambahEdge(N1, N2);
        TambahEdge(N2, N1);
    }
    else
    {
        cout << "Node tidak ditemukan!" << endl;
    }
}

void PrintInfoGraph(Graph G)
{
    adrNode nodeBantu = G.first;
    while (nodeBantu != NULL)
    {
        cout << "Node " << nodeBantu->info << " terhubung ke: ";
        adrEdge edgeBantu = nodeBantu->firstEdge;
        while (edgeBantu != NULL)
        {
            cout << edgeBantu->Node->info << " ";
            edgeBantu = edgeBantu->Next;
        }
        cout << endl;
        nodeBantu = nodeBantu->Next;
    }
}

void ResetVisited(Graph G)
{
    adrNode nodeBantu = G.first;
    while (nodeBantu != NULL)
    {
        nodeBantu->visited = 0;
        nodeBantu = nodeBantu->Next;
    }
}

void DFS(adrNode N)
{
    if (N != NULL && N->visited == 0)
    {
        N->visited = 1;
        cout << N->info << " ";

        adrEdge edgeBantu = N->firstEdge;
        while (edgeBantu != NULL)
        {
            DFS(edgeBantu->Node);
            edgeBantu = edgeBantu->Next;
        }
    }
}

void PrintDFS(Graph G, adrNode N)
{
    ResetVisited(G);
    DFS(N);
    cout << endl;
}
```
### c. main.cpp
```C++
#include "graph.h"

int main()
{
    Graph G;
    CreateGraph(G);

    for (char c = 'A'; c <= 'H'; c++)
    {
        InsertNode(G, c);
    }

    ConnectNode(FindNode(G, 'A'), FindNode(G, 'B'));
    ConnectNode(FindNode(G, 'A'), FindNode(G, 'C'));
    ConnectNode(FindNode(G, 'B'), FindNode(G, 'D'));
    ConnectNode(FindNode(G, 'B'), FindNode(G, 'E'));
    ConnectNode(FindNode(G, 'C'), FindNode(G, 'F'));
    ConnectNode(FindNode(G, 'C'), FindNode(G, 'G'));
    ConnectNode(FindNode(G, 'D'), FindNode(G, 'H'));
    ConnectNode(FindNode(G, 'E'), FindNode(G, 'H'));
    ConnectNode(FindNode(G, 'F'), FindNode(G, 'H'));
    ConnectNode(FindNode(G, 'G'), FindNode(G, 'H'));

    cout << "=== REPRESENTASI ADJACENCY LIST ===" << endl;
    PrintInfoGraph(G);

    cout << endl;
    cout << "=== HASIL PENELUSURAN DFS ===" << endl;
    PrintDFS(G, FindNode(G, 'A'));

    return 0;
}
```
### Output Unguided 2 :

##### Output 1
![Screenshot Output Unguided 2_1](https://github.com/amandaseptianasalsabila-sys/109082500145_Amanda-Septiana-Salsabila_Struktur-Data/blob/main/Modul%20-%2014/Unguided/Unguided%20-%202/Screenshot%202026-12-23%20095034.png?raw=true)

Program ini memodelkan graph tidak berarah menggunakan representasi multilist (adjacency list) dengan informasi node bertipe karakter, di mana InsertNode menyisipkan node di akhir list, FindNode mencari alamat node berdasarkan infonya, dan ConnectNode menghubungkan dua node secara bolak-balik melalui fungsi bantu TambahEdge. Penelusuran dilakukan oleh PrintDFS yang mereset status visited lalu memanggil fungsi DFS secara rekursif untuk mengunjungi node sedalam mungkin sambil menandainya agar tidak dicetak dua kali, yang seluruhnya diuji pada program utama melalui pembuatan node A sampai H, penghubungan sepuluh edge, penampilan adjacency list, dan hasil penelusuran DFS dari node A.

### 3. Buatlah prosedur untuk menampilkan hasil penelusuran BFS. 
### prosedur PrintBFS (Graph G, adrNode N); 

### a. graph.h
```C++
#ifndef GRAPH_H
#define GRAPH_H
#include <iostream>

using namespace std;

typedef char infoGraph;
typedef struct ElmNode *adrNode;
typedef struct ElmEdge *adrEdge;

struct ElmNode
{
    infoGraph info;
    int visited;
    adrEdge firstEdge;
    adrNode Next;
};

struct ElmEdge
{
    adrNode Node;
    adrEdge Next;
};

struct Graph
{
    adrNode first;
};

void CreateGraph(Graph &G);
void InsertNode(Graph &G, infoGraph X);
adrNode FindNode(Graph G, infoGraph X);
void ConnectNode(adrNode N1, adrNode N2);
void PrintInfoGraph(Graph G);
void ResetVisited(Graph G);
void DFS(adrNode N);
void PrintDFS(Graph G, adrNode N);
void PrintBFS(Graph G, adrNode N);

#endif
```
### b. graph.cpp
```C++
#include "graph.h"

void CreateGraph(Graph &G)
{
    G.first = NULL;
}

void InsertNode(Graph &G, infoGraph X)
{
    adrNode nodeBaru = new ElmNode;
    nodeBaru->info = X;
    nodeBaru->visited = 0;
    nodeBaru->firstEdge = NULL;
    nodeBaru->Next = NULL;

    if (G.first == NULL)
    {
        G.first = nodeBaru;
    }
    else
    {
        adrNode nodeBantu = G.first;
        while (nodeBantu->Next != NULL)
        {
            nodeBantu = nodeBantu->Next;
        }
        nodeBantu->Next = nodeBaru;
    }
}

adrNode FindNode(Graph G, infoGraph X)
{
    adrNode nodeBantu = G.first;
    while (nodeBantu != NULL)
    {
        if (nodeBantu->info == X)
        {
            return nodeBantu;
        }
        nodeBantu = nodeBantu->Next;
    }
    return NULL;
}

void TambahEdge(adrNode asal, adrNode tujuan)
{
    adrEdge edgeBaru = new ElmEdge;
    edgeBaru->Node = tujuan;
    edgeBaru->Next = NULL;

    if (asal->firstEdge == NULL)
    {
        asal->firstEdge = edgeBaru;
    }
    else
    {
        adrEdge edgeBantu = asal->firstEdge;
        while (edgeBantu->Next != NULL)
        {
            edgeBantu = edgeBantu->Next;
        }
        edgeBantu->Next = edgeBaru;
    }
}

void ConnectNode(adrNode N1, adrNode N2)
{
    if (N1 != NULL && N2 != NULL)
    {
        TambahEdge(N1, N2);
        TambahEdge(N2, N1);
    }
    else
    {
        cout << "Node tidak ditemukan!" << endl;
    }
}

void PrintInfoGraph(Graph G)
{
    adrNode nodeBantu = G.first;
    while (nodeBantu != NULL)
    {
        cout << "Node " << nodeBantu->info << " terhubung ke: ";
        adrEdge edgeBantu = nodeBantu->firstEdge;
        while (edgeBantu != NULL)
        {
            cout << edgeBantu->Node->info << " ";
            edgeBantu = edgeBantu->Next;
        }
        cout << endl;
        nodeBantu = nodeBantu->Next;
    }
}

void ResetVisited(Graph G)
{
    adrNode nodeBantu = G.first;
    while (nodeBantu != NULL)
    {
        nodeBantu->visited = 0;
        nodeBantu = nodeBantu->Next;
    }
}

void DFS(adrNode N)
{
    if (N != NULL && N->visited == 0)
    {
        N->visited = 1;
        cout << N->info << " ";

        adrEdge edgeBantu = N->firstEdge;
        while (edgeBantu != NULL)
        {
            DFS(edgeBantu->Node);
            edgeBantu = edgeBantu->Next;
        }
    }
}

void PrintDFS(Graph G, adrNode N)
{
    ResetVisited(G);
    DFS(N);
    cout << endl;
}

struct ElmQueue
{
    adrNode node;
    ElmQueue *next;
};

void Enqueue(ElmQueue *&head, ElmQueue *&tail, adrNode N)
{
    ElmQueue *baru = new ElmQueue;
    baru->node = N;
    baru->next = NULL;
    if (head == NULL)
        head = baru;
    else
        tail->next = baru;
    tail = baru;
}

adrNode Dequeue(ElmQueue *&head)
{
    ElmQueue *hapus = head;
    adrNode N = hapus->node;
    head = hapus->next;
    delete hapus;
    return N;
}

void PrintBFS(Graph G, adrNode N)
{
    ResetVisited(G);

    if (N == NULL)
    {
        return;
    }

    ElmQueue *head = NULL, *tail = NULL;
    Enqueue(head, tail, N);
    N->visited = 1;

    while (head != NULL)
    {
        adrNode nodeBantu = Dequeue(head);
        cout << nodeBantu->info << " ";

        adrEdge edgeBantu = nodeBantu->firstEdge;
        while (edgeBantu != NULL)
        {
            if (edgeBantu->Node->visited == 0)
            {
                edgeBantu->Node->visited = 1;
                Enqueue(head, tail, edgeBantu->Node);
            }
            edgeBantu = edgeBantu->Next;
        }
    }
    cout << endl;
}
```
### c. main.cpp
```C++
#include "graph.h"

int main()
{
    Graph G;
    CreateGraph(G);

    for (char c = 'A'; c <= 'H'; c++)
    {
        InsertNode(G, c);
    }

    ConnectNode(FindNode(G, 'A'), FindNode(G, 'B'));
    ConnectNode(FindNode(G, 'A'), FindNode(G, 'C'));
    ConnectNode(FindNode(G, 'B'), FindNode(G, 'D'));
    ConnectNode(FindNode(G, 'B'), FindNode(G, 'E'));
    ConnectNode(FindNode(G, 'C'), FindNode(G, 'F'));
    ConnectNode(FindNode(G, 'C'), FindNode(G, 'G'));
    ConnectNode(FindNode(G, 'D'), FindNode(G, 'H'));
    ConnectNode(FindNode(G, 'E'), FindNode(G, 'H'));
    ConnectNode(FindNode(G, 'F'), FindNode(G, 'H'));
    ConnectNode(FindNode(G, 'G'), FindNode(G, 'H'));

    cout << "=== REPRESENTASI ADJACENCY LIST ===" << endl;
    PrintInfoGraph(G);

    cout << endl;
    cout << "=== HASIL PENELUSURAN DFS ===" << endl;
    PrintDFS(G, FindNode(G, 'A'));

    cout << endl;
    cout << "=== HASIL PENELUSURAN BFS ===" << endl;
    PrintBFS(G, FindNode(G, 'A'));

    return 0;
}
```
### Output Unguided 3 :

##### Output 1
![Screenshot Output Unguided 3_1](https://github.com/amandaseptianasalsabila-sys/109082500145_Amanda-Septiana-Salsabila_Struktur-Data/blob/main/Modul%20-%2014/Unguided/Unguided%20-%203/Screenshot%202026-12-23%20095225.png?raw=true)

Program ini memodelkan graph tidak berarah menggunakan representasi multilist (adjacency list) dengan informasi node bertipe karakter, di mana InsertNode menyisipkan node di akhir list, FindNode mencari alamat node berdasarkan infonya, dan ConnectNode menghubungkan dua node secara bolak-balik melalui fungsi bantu TambahEdge. Penelusuran dilakukan oleh PrintDFS yang memanggil fungsi DFS secara rekursif untuk mengunjungi node sedalam mungkin, serta PrintBFS yang memakai queue buatan sendiri berbasis linked list (Enqueue dan Dequeue) untuk mengunjungi node level demi level, keduanya dengan mereset dan menandai status visited agar tidak ada node yang dicetak dua kali, yang seluruhnya diuji pada program utama melalui pembuatan node A sampai H, penghubungan sepuluh edge, penampilan adjacency list, serta hasil penelusuran DFS dan BFS dari node A.

## Kesimpulan
Praktikum modul 14 ini menunjukkan bahwa graph tidak berarah dapat diimplementasikan secara dinamis menggunakan multilist (adjacency list) berbasis pointer, di mana node induk menyimpan informasi node beserta penunjuk ke list edge, dan setiap edge menyimpan alamat node tujuan. Dengan primitif seperti CreateGraph, InsertNode, FindNode, ConnectNode, dan PrintInfoGraph, graph dengan 8 node dan 10 edge berhasil dibangun, dengan ConnectNode membuat dua edge sekaligus agar hubungan berlaku bolak-balik. Penelusuran graph juga berhasil dilakukan dengan penanda visited yang direset sebelum tiap penelusuran. DFS yang dikerjakan secara rekursif menghasilkan urutan A B D H E F C G karena menelusuri node sedalam mungkin, sedangkan BFS yang memakai queue menghasilkan urutan A B C D E F G H karena mengunjungi node level demi level. Dengan demikian, pemilihan struktur data dan metode penelusuran sangat memengaruhi urutan kunjungan node, dan penanda visited terbukti penting untuk mencegah node dikunjungi lebih dari satu kali.

## Referensi
[1] Informatics Lab. (n.d.). Modul 14 Graph, Struktur Data. Bandung: Fakultas Informatika, Telkom University. 