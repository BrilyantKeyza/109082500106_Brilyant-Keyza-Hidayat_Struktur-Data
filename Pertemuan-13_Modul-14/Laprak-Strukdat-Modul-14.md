# <h1 align="center">Laporan Praktikum Modul 14 - GRAPH</h1>
<p align="center">Brilyant Keyza Hidayat - 109082500106</p>

## Dasar Teori

### A. Pengertian dan Jenis-Jenis Graph<br/>
**Graph** (graf) merupakan struktur data non-linear yang tersusun dari himpunan tidak kosong **simpul (*vertex* atau *node*)** dan **garis penghubung (*edge*)** di antara simpul-simpul tersebut [3]. Analogi sederhananya dapat dilihat pada peta rute perjalanan dari tempat kost menuju kampus: bangunan kost dan *Common Lab* berperan sebagai *vertex*, sedangkan jalan yang menghubungkan keduanya berperan sebagai *edge* [3]. Berbeda dengan *tree* yang berbentuk hierarki satu arah dan tidak memiliki siklus, graph jauh lebih fleksibel karena setiap simpul dapat terhubung ke banyak simpul lain sekaligus, termasuk membentuk lintasan melingkar (*cycle*) [2].

Berdasarkan arah garis penghubungnya, graph dibagi menjadi dua jenis utama [3]:
- **Graph Berarah (*Directed Graph*):** Setiap *edge* memiliki arah panah tertentu. Apabila simpul A terhubung ke simpul B, belum tentu simpul B terhubung balik ke simpul A. Graph jenis ini sering diterapkan untuk menyelesaikan persoalan **Topological Sort**, yaitu mengubah urutan parsial (misalnya prasyarat $X < Y$, artinya $X$ harus dikerjakan sebelum $Y$) menjadi urutan linear yang valid [3].
- **Graph Tidak Berarah (*Undirected Graph*):** Setiap *edge* tidak memiliki arah sehingga hubungan antar dua simpul otomatis berlaku dua arah (bolak-balik antara A dan B). Dua simpul dikatakan **bertetangga (*adjacent*)** jika dihubungkan langsung oleh sebuah *edge*. Selain itu, setiap *edge* juga dapat diberi **bobot (*weight*)** yang merepresentasikan nilai jarak, biaya transportasi, maupun waktu tempuh [3].

### B. Representasi Graph<br/>
Keterhubungan antar simpul dalam graph dapat direpresentasikan ke dalam kode program menggunakan dua pendekatan utama [3]:
- **Adjacency Matrix (Array 2 Dimensi):** Graph direpresentasikan sebagai matriks berukuran $n \times n$, dengan $n$ adalah jumlah simpul. Nilai `1` menandakan kedua simpul bertetangga dan nilai `0` menandakan tidak terhubung langsung. Pendekatan ini memiliki ukuran statis sehingga kurang fleksibel jika jumlah simpul sering berubah.
- **Adjacency List (Multi Linked List):** Pendekatan ini bersifat dinamis karena memanfaatkan prinsip *Multi Linked List*, sehingga jumlah simpul maupun koneksinya dapat ditambah atau dikurangi tanpa terbatasi ukuran array [1], [3]. Dalam implementasinya, terdapat **list induk (`ElmNode`)** yang menyimpan informasi simpul, penanda `visited`, pointer `firstEdge`, dan pointer `Next`, serta **list anak (`ElmEdge`)** yang menyimpan pointer `Node` menunjuk langsung ke alamat simpul tujuan di list induk beserta pointer `Next` [3]. Khusus pada *undirected graph*, menghubungkan dua simpul berarti menambahkan dua *edge* secara bolak-balik pada masing-masing simpul.

### C. Metode Penelusuran Graph (BFS dan DFS)<br/>
Karena graph dapat memuat jalur melingkar (*cycle*), setiap algoritma penelusuran wajib menggunakan penanda **`visited`** agar simpul yang sudah dikunjungi tidak diproses ulang dan tidak menyebabkan perulangan tanpa henti [3]. Dua metode penelusuran utama pada graph adalah [1], [3]:
- **Breadth First Search (BFS):** Menelusuri graph secara melebar per tingkat kedalaman (*level by level*) dari kiri ke kanan sebelum turun ke level berikutnya. Algoritma BFS menggunakan struktur data bantu **Queue (FIFO)**, sehingga simpul tetangga yang ditemukan lebih awal akan dimasukkan ke antrean dan diproses terlebih dahulu [1].
- **Depth First Search (DFS):** Menelusuri graph secara mendalam dengan menyusuri satu cabang sejauh mungkin hingga mencapai ujung, lalu mundur (*backtrack*) untuk mengeksplorasi cabang lainnya. Algoritma DFS menggunakan struktur data bantu **Stack (LIFO)** atau pendekatan **rekursif** (*call stack* sistem) [1].

## Guided

### 1. Implementasi Undirected Graph (Adjacency List, BFS, dan DFS)

#### graph.h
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

#### graph.cpp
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
    adrNode nodeLainnya = G.First;
    while (nodeLainnya != NULL)
    {
        DisconnectNode(nodeLainnya, nodeHapus);
        nodeLainnya = nodeLainnya->Next;
    }

    // 3. Hapus semua Edge yang KELUAR dari nodeHapus (Outgoing Edges)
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
        G.First = nodeHapus->Next;
    }
    else
    {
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
            cout << edgeBantu->Node->info << " ";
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

    Qyu.push(StartNode);
    StartNode->visited = 1;

    cout << "BFS Traversal: ";
    while (!Qyu.empty())
    {
        adrNode nodeBantu = Qyu.front();
        Qyu.pop();
        cout << nodeBantu->info << " - ";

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

#### main.cpp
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

Program ini berfungsi untuk mengimplementasikan struktur data Undirected Graph berbasis *Adjacency List* (*Multi Linked List*) yang menyimpan simpul bertipe `char`. Cara kerjanya dimulai dari penambahan enam simpul (`A` hingga `F`) menggunakan `InsertNode` (*insert last*) dan penyambungan dua arah menggunakan `ConnectNode` (*insert first* pada list *edge*). Program ini juga mendemonstrasikan penelusuran BFS menggunakan `<queue>`, penelusuran DFS menggunakan `<stack>` (dengan pemanggilan `ResetVisited` di awal agar status kunjungan kembali bersih), serta penghapusan simpul secara aman lewat `DeleteNode` yang terlebih dahulu memutus seluruh sisi masuk (*incoming edges*) dan menghapus seluruh sisi keluar (*outgoing edges*) sebelum simpul dihapus dari memori.

## Unguided

### 1. Buatlah ADT Graph tidak berarah file `graph.h`, implementasikan pada `graph.cpp`, dan uji hasil implementasi ADT pada `main.cpp` sesuai ilustrasi graph `A`–`H` pada modul.

```
Type infoGraph : char
Type adrNode : pointer to ElmNode
Type adrEdge : pointer to ElmEdge
Type ElmNode <
    info : infoGraph
    visited : integer
    firstEdge : adrEdge
    Next : adrNode
>
Type ElmEdge <
    Node : adrNode
    Next : adrEdge
>
Type Graph <
    first : adrNode
>
procedure CreateGraph (input/output G : Graph)
procedure InsertNode (input/output G : Graph, input X : infoGraph)
procedure ConnectNode (input/output N1, N2 : adrNode)
procedure PrintInfoGraph (input G : Graph)
```

#### graph.h
```C++
#ifndef GRAPH_H_INCLUDED
#define GRAPH_H_INCLUDED

#include <iostream>
using namespace std;

#define Nil NULL

typedef char infoGraph;
typedef struct ElmNode *adrNode;
typedef struct ElmEdge *adrEdge;

struct ElmNode {
    infoGraph info;
    int visited;
    adrEdge firstEdge;
    adrNode Next;
};

struct ElmEdge {
    adrNode Node;
    adrEdge Next;
};

struct Graph {
    adrNode first;
};

void CreateGraph(Graph &G);
adrNode AlokasiNode(infoGraph X);
adrEdge AlokasiEdge(adrNode N);
void InsertNode(Graph &G, infoGraph X);
adrNode FindNode(Graph G, infoGraph X);
void ConnectNode(adrNode &N1, adrNode &N2);
void PrintInfoGraph(Graph G);

#endif
```

#### graph.cpp
```C++
#include "graph.h"

void CreateGraph(Graph &G) {
    G.first = Nil;
}

adrNode AlokasiNode(infoGraph X) {
    adrNode P = new ElmNode;
    P->info = X;
    P->visited = 0;
    P->firstEdge = Nil;
    P->Next = Nil;
    return P;
}

adrEdge AlokasiEdge(adrNode N) {
    adrEdge E = new ElmEdge;
    E->Node = N;
    E->Next = Nil;
    return E;
}

void InsertNode(Graph &G, infoGraph X) {
    adrNode P = AlokasiNode(X);
    if (G.first == Nil) {
        G.first = P;
    } else {
        adrNode Q = G.first;
        while (Q->Next != Nil) {
            Q = Q->Next;
        }
        Q->Next = P;
    }
}

adrNode FindNode(Graph G, infoGraph X) {
    adrNode P = G.first;
    while (P != Nil) {
        if (P->info == X) {
            return P;
        }
        P = P->Next;
    }
    return Nil;
}

void ConnectNode(adrNode &N1, adrNode &N2) {
    if (N1 != Nil && N2 != Nil) {
        adrEdge E1 = AlokasiEdge(N2);
        if (N1->firstEdge == Nil) {
            N1->firstEdge = E1;
        } else {
            adrEdge Q = N1->firstEdge;
            while (Q->Next != Nil) {
                Q = Q->Next;
            }
            Q->Next = E1;
        }

        adrEdge E2 = AlokasiEdge(N1);
        if (N2->firstEdge == Nil) {
            N2->firstEdge = E2;
        } else {
            adrEdge Q = N2->firstEdge;
            while (Q->Next != Nil) {
                Q = Q->Next;
            }
            Q->Next = E2;
        }
    }
}

void PrintInfoGraph(Graph G) {
    adrNode P = G.first;
    while (P != Nil) {
        cout << "Node " << P->info << " : ";
        adrEdge E = P->firstEdge;
        while (E != Nil) {
            cout << E->Node->info << " ";
            E = E->Next;
        }
        cout << endl;
        P = P->Next;
    }
}
```

#### main.cpp
```C++
#include <iostream>
#include "graph.h"

using namespace std;

int main() {
    Graph G;
    CreateGraph(G);

    InsertNode(G, 'A');
    InsertNode(G, 'B');
    InsertNode(G, 'C');
    InsertNode(G, 'D');
    InsertNode(G, 'E');
    InsertNode(G, 'F');
    InsertNode(G, 'G');
    InsertNode(G, 'H');

    adrNode A = FindNode(G, 'A');
    adrNode B = FindNode(G, 'B');
    adrNode C = FindNode(G, 'C');
    adrNode D = FindNode(G, 'D');
    adrNode E = FindNode(G, 'E');
    adrNode F = FindNode(G, 'F');
    adrNode Gnode = FindNode(G, 'G');
    adrNode H = FindNode(G, 'H');

    ConnectNode(A, B);
    ConnectNode(A, C);
    ConnectNode(B, D);
    ConnectNode(B, E);
    ConnectNode(C, F);
    ConnectNode(C, Gnode);
    ConnectNode(D, H);
    ConnectNode(E, H);
    ConnectNode(F, H);
    ConnectNode(Gnode, H);

    PrintInfoGraph(G);

    return 0;
}
```

### Output Unguided 1 :

##### Output 1
![Screenshot Output Unguided 1_1](https://github.com/BrilyantKeyza/109082500106_Brilyant-Keyza-Hidayat_Struktur-Data/blob/main/Pertemuan-13_Modul-14/Output/output-unguided-1.png?raw=true)

Program ini mengimplementasikan ADT Undirected Graph berbasis Multi Linked List untuk memodelkan ilustrasi graph `A` sampai `H` pada modul. Secara cara kerjanya, `CreateGraph` menginisialisasi graph kosong, lalu `InsertNode` menambahkan delapan simpul secara berurutan di akhir list utama. Prosedur `ConnectNode` menerima langsung dua pointer alamat simpul (`adrNode`) dan menyisipkan *edge* dua arah di bagian akhir (*insert last*) agar urutan simpul tetangga tersusun rapi dari kiri ke kanan sebelum ditampilkan seluruhnya oleh `PrintInfoGraph`.

### 2. Buatlah prosedur untuk menampilkan hasil penelusuran DFS 
### prosedur PrintDFS (Graph G, adrNode N);

#### graph.h
```C++
#ifndef GRAPH_H_INCLUDED
#define GRAPH_H_INCLUDED

#include <iostream>
using namespace std;

#define Nil NULL

typedef char infoGraph;
typedef struct ElmNode *adrNode;
typedef struct ElmEdge *adrEdge;

struct ElmNode {
    infoGraph info;
    int visited;
    adrEdge firstEdge;
    adrNode Next;
};

struct ElmEdge {
    adrNode Node;
    adrEdge Next;
};

struct Graph {
    adrNode first;
};

void CreateGraph(Graph &G);
adrNode AlokasiNode(infoGraph X);
adrEdge AlokasiEdge(adrNode N);
void InsertNode(Graph &G, infoGraph X);
adrNode FindNode(Graph G, infoGraph X);
void ConnectNode(adrNode &N1, adrNode &N2);
void PrintInfoGraph(Graph G);
void ResetVisited(Graph &G);
void DFS(adrNode N);
void PrintDFS(Graph G, adrNode N);

#endif
```

#### graph.cpp
```C++
#include "graph.h"

void CreateGraph(Graph &G) {
    G.first = Nil;
}

adrNode AlokasiNode(infoGraph X) {
    adrNode P = new ElmNode;
    P->info = X;
    P->visited = 0;
    P->firstEdge = Nil;
    P->Next = Nil;
    return P;
}

adrEdge AlokasiEdge(adrNode N) {
    adrEdge E = new ElmEdge;
    E->Node = N;
    E->Next = Nil;
    return E;
}

void InsertNode(Graph &G, infoGraph X) {
    adrNode P = AlokasiNode(X);
    if (G.first == Nil) {
        G.first = P;
    } else {
        adrNode Q = G.first;
        while (Q->Next != Nil) {
            Q = Q->Next;
        }
        Q->Next = P;
    }
}

adrNode FindNode(Graph G, infoGraph X) {
    adrNode P = G.first;
    while (P != Nil) {
        if (P->info == X) {
            return P;
        }
        P = P->Next;
    }
    return Nil;
}

void ConnectNode(adrNode &N1, adrNode &N2) {
    if (N1 != Nil && N2 != Nil) {
        adrEdge E1 = AlokasiEdge(N2);
        if (N1->firstEdge == Nil) {
            N1->firstEdge = E1;
        } else {
            adrEdge Q = N1->firstEdge;
            while (Q->Next != Nil) {
                Q = Q->Next;
            }
            Q->Next = E1;
        }

        adrEdge E2 = AlokasiEdge(N1);
        if (N2->firstEdge == Nil) {
            N2->firstEdge = E2;
        } else {
            adrEdge Q = N2->firstEdge;
            while (Q->Next != Nil) {
                Q = Q->Next;
            }
            Q->Next = E2;
        }
    }
}

void PrintInfoGraph(Graph G) {
    adrNode P = G.first;
    while (P != Nil) {
        cout << "Node " << P->info << " : ";
        adrEdge E = P->firstEdge;
        while (E != Nil) {
            cout << E->Node->info << " ";
            E = E->Next;
        }
        cout << endl;
        P = P->Next;
    }
}

void ResetVisited(Graph &G) {
    adrNode P = G.first;
    while (P != Nil) {
        P->visited = 0;
        P = P->Next;
    }
}

void DFS(adrNode N) {
    if (N == Nil) return;
    N->visited = 1;
    cout << N->info << " ";
    adrEdge E = N->firstEdge;
    while (E != Nil) {
        if (E->Node->visited == 0) {
            DFS(E->Node);
        }
        E = E->Next;
    }
}

void PrintDFS(Graph G, adrNode N) {
    ResetVisited(G);
    DFS(N);
    cout << endl;
}
```

#### main.cpp
```C++
#include <iostream>
#include "graph.h"

using namespace std;

int main() {
    Graph G;
    CreateGraph(G);

    InsertNode(G, 'A');
    InsertNode(G, 'B');
    InsertNode(G, 'C');
    InsertNode(G, 'D');
    InsertNode(G, 'E');
    InsertNode(G, 'F');
    InsertNode(G, 'G');
    InsertNode(G, 'H');

    adrNode A = FindNode(G, 'A');
    adrNode B = FindNode(G, 'B');
    adrNode C = FindNode(G, 'C');
    adrNode D = FindNode(G, 'D');
    adrNode E = FindNode(G, 'E');
    adrNode F = FindNode(G, 'F');
    adrNode Gnode = FindNode(G, 'G');
    adrNode H = FindNode(G, 'H');

    ConnectNode(A, B);
    ConnectNode(A, C);
    ConnectNode(B, D);
    ConnectNode(B, E);
    ConnectNode(C, F);
    ConnectNode(C, Gnode);
    ConnectNode(D, H);
    ConnectNode(E, H);
    ConnectNode(F, H);
    ConnectNode(Gnode, H);

    cout << "Info Graph:" << endl;
    PrintInfoGraph(G);

    cout << "\nHasil Penelusuran DFS dari A:" << endl;
    PrintDFS(G, A);

    return 0;
}
```

### Output Unguided 2 :

##### Output 1
![Screenshot Output Unguided 2_1](https://github.com/BrilyantKeyza/109082500106_Brilyant-Keyza-Hidayat_Struktur-Data/blob/main/Pertemuan-13_Modul-14/Output/output-unguided-2.png?raw=true)

Program ini mengembangkan ADT Graph sebelumnya dengan menambahkan fitur penelusuran Depth First Search (DFS) secara rekursif. Sebelum kunjungan dimulai, prosedur `PrintDFS` memanggil `ResetVisited` untuk mengembalikan seluruh penanda `visited` menjadi `0`. Selanjutnya fungsi `DFS` menandai simpul aktif sebagai sudah dikunjungi, mencetak nilainya, lalu langsung menelusuri tetangga pertama yang belum dikunjungi sedalam mungkin sebelum mundur ke cabang lain, sehingga dari simpul awal `A` diperoleh urutan `A B D H E F C G`.

### 3. Buatlah prosedur untuk menampilkan hasil penelusuran BFS (`PrintBFS(Graph G, adrNode N)`).

#### graph.h
```C++
#ifndef GRAPH_H_INCLUDED
#define GRAPH_H_INCLUDED

#include <iostream>
using namespace std;

#define Nil NULL

typedef char infoGraph;
typedef struct ElmNode *adrNode;
typedef struct ElmEdge *adrEdge;

struct ElmNode {
    infoGraph info;
    int visited;
    adrEdge firstEdge;
    adrNode Next;
};

struct ElmEdge {
    adrNode Node;
    adrEdge Next;
};

struct Graph {
    adrNode first;
};

void CreateGraph(Graph &G);
adrNode AlokasiNode(infoGraph X);
adrEdge AlokasiEdge(adrNode N);
void InsertNode(Graph &G, infoGraph X);
adrNode FindNode(Graph G, infoGraph X);
void ConnectNode(adrNode &N1, adrNode &N2);
void PrintInfoGraph(Graph G);
void ResetVisited(Graph &G);
void DFS(adrNode N);
void PrintDFS(Graph G, adrNode N);
void PrintBFS(Graph G, adrNode N);

#endif
```

#### graph.cpp
```C++
#include "graph.h"
#include <queue>

void CreateGraph(Graph &G) {
    G.first = Nil;
}

adrNode AlokasiNode(infoGraph X) {
    adrNode P = new ElmNode;
    P->info = X;
    P->visited = 0;
    P->firstEdge = Nil;
    P->Next = Nil;
    return P;
}

adrEdge AlokasiEdge(adrNode N) {
    adrEdge E = new ElmEdge;
    E->Node = N;
    E->Next = Nil;
    return E;
}

void InsertNode(Graph &G, infoGraph X) {
    adrNode P = AlokasiNode(X);
    if (G.first == Nil) {
        G.first = P;
    } else {
        adrNode Q = G.first;
        while (Q->Next != Nil) {
            Q = Q->Next;
        }
        Q->Next = P;
    }
}

adrNode FindNode(Graph G, infoGraph X) {
    adrNode P = G.first;
    while (P != Nil) {
        if (P->info == X) {
            return P;
        }
        P = P->Next;
    }
    return Nil;
}

void ConnectNode(adrNode &N1, adrNode &N2) {
    if (N1 != Nil && N2 != Nil) {
        adrEdge E1 = AlokasiEdge(N2);
        if (N1->firstEdge == Nil) {
            N1->firstEdge = E1;
        } else {
            adrEdge Q = N1->firstEdge;
            while (Q->Next != Nil) {
                Q = Q->Next;
            }
            Q->Next = E1;
        }

        adrEdge E2 = AlokasiEdge(N1);
        if (N2->firstEdge == Nil) {
            N2->firstEdge = E2;
        } else {
            adrEdge Q = N2->firstEdge;
            while (Q->Next != Nil) {
                Q = Q->Next;
            }
            Q->Next = E2;
        }
    }
}

void PrintInfoGraph(Graph G) {
    adrNode P = G.first;
    while (P != Nil) {
        cout << "Node " << P->info << " : ";
        adrEdge E = P->firstEdge;
        while (E != Nil) {
            cout << E->Node->info << " ";
            E = E->Next;
        }
        cout << endl;
        P = P->Next;
    }
}

void ResetVisited(Graph &G) {
    adrNode P = G.first;
    while (P != Nil) {
        P->visited = 0;
        P = P->Next;
    }
}

void DFS(adrNode N) {
    if (N == Nil) return;
    N->visited = 1;
    cout << N->info << " ";
    adrEdge E = N->firstEdge;
    while (E != Nil) {
        if (E->Node->visited == 0) {
            DFS(E->Node);
        }
        E = E->Next;
    }
}

void PrintDFS(Graph G, adrNode N) {
    ResetVisited(G);
    DFS(N);
    cout << endl;
}

void PrintBFS(Graph G, adrNode N) {
    if (N == Nil) return;
    ResetVisited(G);
    queue<adrNode> Q;
    N->visited = 1;
    Q.push(N);

    while (!Q.empty()) {
        adrNode P = Q.front();
        Q.pop();
        cout << P->info << " ";

        adrEdge E = P->firstEdge;
        while (E != Nil) {
            if (E->Node->visited == 0) {
                E->Node->visited = 1;
                Q.push(E->Node);
            }
            E = E->Next;
        }
    }
    cout << endl;
}
```

#### main.cpp
```C++
#include <iostream>
#include "graph.h"

using namespace std;

int main() {
    Graph G;
    CreateGraph(G);

    InsertNode(G, 'A');
    InsertNode(G, 'B');
    InsertNode(G, 'C');
    InsertNode(G, 'D');
    InsertNode(G, 'E');
    InsertNode(G, 'F');
    InsertNode(G, 'G');
    InsertNode(G, 'H');

    adrNode A = FindNode(G, 'A');
    adrNode B = FindNode(G, 'B');
    adrNode C = FindNode(G, 'C');
    adrNode D = FindNode(G, 'D');
    adrNode E = FindNode(G, 'E');
    adrNode F = FindNode(G, 'F');
    adrNode Gnode = FindNode(G, 'G');
    adrNode H = FindNode(G, 'H');

    ConnectNode(A, B);
    ConnectNode(A, C);
    ConnectNode(B, D);
    ConnectNode(B, E);
    ConnectNode(C, F);
    ConnectNode(C, Gnode);
    ConnectNode(D, H);
    ConnectNode(E, H);
    ConnectNode(F, H);
    ConnectNode(Gnode, H);

    cout << "Info Graph:" << endl;
    PrintInfoGraph(G);

    cout << "\nHasil Penelusuran DFS dari A:" << endl;
    PrintDFS(G, A);

    cout << "\nHasil Penelusuran BFS dari A:" << endl;
    PrintBFS(G, A);

    return 0;
}
```

### Output Unguided 3 :

##### Output 1
![Screenshot Output Unguided 3_1](https://github.com/BrilyantKeyza/109082500106_Brilyant-Keyza-Hidayat_Struktur-Data/blob/main/Pertemuan-13_Modul-14/Output/output-unguided-3.png?raw=true)

Program ini melengkapi ADT Graph dengan menambahkan prosedur penelusuran Breadth First Search (BFS) menggunakan antrean `queue<adrNode>` dari pustaka `<queue>`. Setelah status `visited` di-reset menjadi `0`, simpul awal ditandai dan dimasukkan ke antrean; pada setiap iterasi, simpul terdepan dikeluarkan (`pop`) untuk dicetak dan seluruh tetangganya yang belum dikunjungi langsung ditandai lalu dimasukkan ke belakang antrean (`push`). Mekanisme FIFO ini memastikan penelusuran berjalan melebar per tingkat kedalaman dari kiri ke kanan, menghasilkan urutan `A B C D E F G H`.

## Kesimpulan
Kesimpulannya pada praktikum Modul 14, struktur data **Graph** mampu memodelkan hubungan kompleks antar objek secara bebas—baik berarah (*directed*) maupun tidak berarah (*undirected*)—menggunakan kumpulan simpul (*vertex*) dan penghubung (*edge*). Representasi **Adjacency List** berbasis *Multi Linked List* terbukti sangat dinamis karena memungkinkan penambahan dan penghapusan simpul maupun koneksi secara fleksibel, meskipun penghapusan simpul menuntut kehati-hatian ekstra untuk memutus seluruh sisi masuk dan sisi keluarnya terlebih dahulu agar tidak meninggalkan pointer liar maupun kebocoran memori. Melalui pengerjaan *guided* dan *unguided*, materi ini sekaligus memadukan konsep struktur data dari modul-modul sebelumnya, yaitu pemanfaatan `visited` bersama **Queue (FIFO)** pada penelusuran melebar **BFS** dan **Stack (LIFO)** maupun **rekursif** pada penelusuran mendalam **DFS** untuk menjelajahi seluruh isi graph dengan aman dan akurat.

## Referensi
[1] Prasetyo, T. B., Sintiari, N. L. D., & Telaumbanua, K. (2026). Analisis Komparatif Pola Traversal BFS dan DFS pada Graf Jaringan Jalan Nyata untuk Sistem Distribusi Kurir. *Jurnal Sifo Mikroskil (JSM)*, 27(1), 127-146. https://doi.org/10.55601/jsm.v27i1.1941
<br>[2] Triase. (2020). Diktat Edisi Revisi : STRUKTUR DATA. Medan: Universitas Islam Negeri Sumatera Utara.
<br>[3] Modul 14: GRAPH. Modul Praktikum Struktur Data(Referensi Modul).
<br>