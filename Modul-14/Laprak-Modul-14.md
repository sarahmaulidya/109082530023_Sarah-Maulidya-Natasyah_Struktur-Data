# <h1 align="center">Laporan Praktikum Modul 14 - Graph </h1>
<p align="center">Sarah Maulidya Natasyah - 109082530023</p>

## Dasar Teori
### A. Pengertian Graph <br/>
Graph adalah himpunan node (vertex) yang dihubungkan oleh edge, ditulis G = (V, E) [1][2][3]. Dua node dikatakan bertetangga jika dihubungkan langsung oleh sebuah edge [1]. Berdasarkan arah edge, graph dibagi dua [1][3]:
- Graph berarah (directed): edge memiliki arah, jadi A ke B belum tentu berarti B ke A.
- Graph tidak berarah (undirected): edge berlaku dua arah, jadi A terhubung ke B berarti B juga terhubung ke A.

### B. Representasi Graph <br/>
Graph bisa direpresentasikan dengan matriks ketetanggaan (array 2 dimensi n x n) atau multi linked list (adjacency list) [1][2][3]. Pada praktikum dipakai multi linked list, dengan list induk untuk node dan list anak untuk edge [1]:
```C++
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
```
ElmNode menyimpan info, penanda visited, dan firstEdge ke edge pertamanya. ElmEdge menyimpan Node tujuan dan Next ke edge berikutnya. Primitif dasarnya CreateGraph, InsertNode, ConnectNode, dan PrintInfoGraph [1]. Pada graph tidak berarah, ConnectNode dipanggil dua kali agar edge berlaku dua arah [1][3].

### C. Penelusuran Graph <br/>
Penelusuran graph mengunjungi semua node yang bisa dicapai dari node awal. visited dipakai untuk menandai node yang sudah dikunjungi supaya tidak dikunjungi dua kali [1][3].
- Breadth First Search (BFS): mengunjungi node level demi level, mulai dari node awal lalu semua tetangganya, dan seterusnya. BFS memakai queue [1][3].
- Depth First Search (DFS): menelusuri satu cabang sedalam mungkin sebelum kembali ke cabang lain. DFS memakai stack atau rekursi [1][3].
Keduanya berkompleksitas O(V + E) pada adjacency list [3].

### D. Topological Sort <br/>
Topological sort mengubah urutan parsial (graph berarah, X < Y berarti X sebelum Y) menjadi urutan linear. Prosesnya dilakukan dengan memilih elemen yang tidak punya predecessor, pindahkan ke hasil, hapus dari himpunan, lalu ulangi sampai himpunan kosong [1][3]. Satu urutan parsial bisa menghasilkan beberapa urutan linear [1].

## Guided
### a. File graph.h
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
### b. File graph.cpp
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
### c. File main.cpp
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
Program ini membuat graph tidak berarah menggunakan multi linked list, yaitu list induk berisi node `ElmNode` dan setiap node memiliki list edge `ElmEdge` yang menghubungkannya dengan node lain. `InsertNode` menambahkan node di akhir list, `FindNode` mencari node berdasarkan info, dan `ConnectNode` menghubungkan dua node secara dua arah. `DeleteNode` menghapus node beserta edge yang terhubung dengannya. `PrintBFS` menelusuri graph level demi level menggunakan queue, sedangkan `PrintDFS` menelusuri satu cabang sedalam mungkin menggunakan stack. Keduanya menggunakan `visited` agar node tidak dikunjungi berulang kali. Pada program utama dibuat 6 node (A–F) dengan 8 edge, kemudian ditampilkan adjacency list dan hasil traversal sebelum dan sesudah node E dihapus.

## Unguided 
### 1. Buatlah ADT Graph tidak berarah file “graph.h”:
```C++
Type infoGraph: char
Type adrNode : pointer to ElmNode
Type adrEdge : pointer to ElmNode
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
procedure InsertNode (input/output G : Graph, input X : infotype)
procedure ConnectNode (input/output N1, N2 : adrNode)
procedure PrintInfoGraph (input G : Graph)
```
Buatlah implementasi ADT Graph pada file `graph.cpp` dan cobalah hasil implementasi ADT pada file `main.cpp`.

![Ilustrasi Graph](https://github.com/sarahmaulidya/109082530023_Sarah-Maulidya-Natasyah_Struktur-Data/blob/main/Modul-14/Unguided/Unguided-1/Ilustrasi-Graph.png?raw=true)

#### a. File graph.h
```C++
#ifndef GRAPH_H
#define GRAPH_H

#include <iostream>
using namespace std;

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
void InsertNode(Graph &G, infoGraph X);
adrNode FindNode(Graph G, infoGraph X);
void InsertEdge(adrNode dari, adrNode ke);
void ConnectNode(adrNode N1, adrNode N2);
void PrintInfoGraph(Graph G);

#endif
```
#### b. File graph.cpp
```C++
#include "graph.h"

void CreateGraph(Graph &G) {
    G.first = NULL;
}

void InsertNode(Graph &G, infoGraph X) {
    adrNode P = new ElmNode;
    P->info = X;
    P->visited = 0;
    P->firstEdge = NULL;
    P->Next = NULL;
    if (G.first == NULL) {
        G.first = P;
    } else {
        adrNode Q = G.first;
        while (Q->Next != NULL) {
            Q = Q->Next;
        }
        Q->Next = P;
    }
}

adrNode FindNode(Graph G, infoGraph X) {
    adrNode P = G.first;
    while (P != NULL) {
        if (P->info == X) {
            return P;
        }
        P = P->Next;
    }
    return NULL;
}

void InsertEdge(adrNode dari, adrNode ke) {
    adrEdge E = new ElmEdge;
    E->Node = ke;
    E->Next = NULL;
    if (dari->firstEdge == NULL) {
        dari->firstEdge = E;
    } else {
        adrEdge Q = dari->firstEdge;
        while (Q->Next != NULL) {
            Q = Q->Next;
        }
        Q->Next = E;
    }
}

void ConnectNode(adrNode N1, adrNode N2) {
    if (N1 == NULL || N2 == NULL) {
        return;
    }
    InsertEdge(N1, N2);
    InsertEdge(N2, N1);
}

void PrintInfoGraph(Graph G) {
    adrNode P = G.first;
    while (P != NULL) {
        cout << "Node " << P->info << " terhubung ke:";
        adrEdge E = P->firstEdge;
        while (E != NULL) {
            cout << " " << E->Node->info;
            E = E->Next;
        }
        cout << endl;
        P = P->Next;
    }
}
```
#### c. File main.cpp
```C++
#include "graph.h"

int main() {
    Graph G;
    CreateGraph(G);

    for (char c = 'A'; c <= 'H'; c++) {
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

    PrintInfoGraph(G);
    return 0;
}
```
### Output Unguided 1 :

##### Output 1
![Screenshot Output Unguided 1](https://github.com/sarahmaulidya/109082530023_Sarah-Maulidya-Natasyah_Struktur-Data/blob/main/Modul-14/Screenshot_Output/Output-Unguided-1.png?raw=true)

Program ini membuat graph tidak berarah dengan representasi multi linked list yaitu list induk berisi node `ElmNode` dan list anak berisi edge `ElmEdge` dari tiap node. `InsertNode` menambah node di akhir list, sedangkan `FindNode` mencari alamat node berdasarkan infonya. `FindNode` ditambahkan karena `ConnectNode` menerima alamat node `adrNode`, bukan info, jadi alamatnya harus dicari dulu. Karena graph tidak berarah, `ConnectNode` memanggil `InsertEdge` dua kali, N1 ke N2 dan N2 ke N1. `InsertEdge` menambah satu edge di akhir list edge sebuah node. `PrintInfoGraph` menampilkan tiap node beserta node-node yang terhubung dengannya. Di main, node A sampai H dibuat lalu dihubungkan sesuai Gambar Ilustrasi-Graph.

### 2. Buatlah prosedur untuk menampilkanhasil penelusuran DFS.
prosedur PrintDFS (Graph G, adrNode N);

#### a. File graph.h
```C++
#ifndef GRAPH_H
#define GRAPH_H

#include <iostream>
using namespace std;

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

typedef struct ElmAntri *adrAntri;

struct ElmAntri {
    adrNode info;
    adrAntri Next;
};

struct Stack {
    adrAntri Top;
};

void CreateGraph(Graph &G);
void InsertNode(Graph &G, infoGraph X);
adrNode FindNode(Graph G, infoGraph X);
void InsertEdge(adrNode dari, adrNode ke);
void ConnectNode(adrNode N1, adrNode N2);
void PrintInfoGraph(Graph G);

void CreateStack(Stack &S);
bool StackKosong(Stack S);
void Push(Stack &S, adrNode x);
adrNode Pop(Stack &S);
void PrintDFS(Graph G, adrNode N);

#endif
```
#### b. File graph.cpp
```C++
#include "graph.h"

void CreateGraph(Graph &G) {
    G.first = NULL;
}

void InsertNode(Graph &G, infoGraph X) {
    adrNode P = new ElmNode;
    P->info = X;
    P->visited = 0;
    P->firstEdge = NULL;
    P->Next = NULL;
    if (G.first == NULL) {
        G.first = P;
    } else {
        adrNode Q = G.first;
        while (Q->Next != NULL) {
            Q = Q->Next;
        }
        Q->Next = P;
    }
}

adrNode FindNode(Graph G, infoGraph X) {
    adrNode P = G.first;
    while (P != NULL) {
        if (P->info == X) {
            return P;
        }
        P = P->Next;
    }
    return NULL;
}

void InsertEdge(adrNode dari, adrNode ke) {
    adrEdge E = new ElmEdge;
    E->Node = ke;
    E->Next = NULL;
    if (dari->firstEdge == NULL) {
        dari->firstEdge = E;
    } else {
        adrEdge Q = dari->firstEdge;
        while (Q->Next != NULL) {
            Q = Q->Next;
        }
        Q->Next = E;
    }
}

void ConnectNode(adrNode N1, adrNode N2) {
    if (N1 == NULL || N2 == NULL) {
        return;
    }
    InsertEdge(N1, N2);
    InsertEdge(N2, N1);
}

void PrintInfoGraph(Graph G) {
    adrNode P = G.first;
    while (P != NULL) {
        cout << "Node " << P->info << " terhubung ke:";
        adrEdge E = P->firstEdge;
        while (E != NULL) {
            cout << " " << E->Node->info;
            E = E->Next;
        }
        cout << endl;
        P = P->Next;
    }
}

void CreateStack(Stack &S) {
    S.Top = NULL;
}

bool StackKosong(Stack S) {
    return S.Top == NULL;
}

void Push(Stack &S, adrNode x) {
    adrAntri P = new ElmAntri;
    P->info = x;
    P->Next = S.Top;
    S.Top = P;
}

adrNode Pop(Stack &S) {
    adrAntri P = S.Top;
    adrNode x = P->info;
    S.Top = P->Next;
    delete P;
    return x;
}

void PrintDFS(Graph G, adrNode N) {
    if (N == NULL) {
        return;
    }
    adrNode P = G.first;
    while (P != NULL) {
        P->visited = 0;
        P = P->Next;
    }

    Stack S, T;
    CreateStack(S);
    Push(S, N);
    cout << "DFS :";
    while (!StackKosong(S)) {
        adrNode X = Pop(S);
        if (X->visited == 0) {
            X->visited = 1;
            cout << " " << X->info;
            CreateStack(T);
            adrEdge E = X->firstEdge;
            while (E != NULL) {
                if (E->Node->visited == 0) {
                    Push(T, E->Node);
                }
                E = E->Next;
            }
            while (!StackKosong(T)) {
                Push(S, Pop(T));
            }
        }
    }
    cout << endl;
}
```
#### c. File main.cpp
```C++
#include "graph.h"

int main() {
    Graph G;
    CreateGraph(G);

    for (char c = 'A'; c <= 'H'; c++) {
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

    PrintInfoGraph(G);

    PrintDFS(G, FindNode(G, 'A'));
    return 0;
}
```
### Output Unguided 2 :

##### Output 1
![Screenshot Output Unguided 2](https://github.com/sarahmaulidya/109082530023_Sarah-Maulidya-Natasyah_Struktur-Data/blob/main/Modul-14/Screenshot_Output/Output-Unguided-2.png?raw=true)

Pada soal ini ditambahkan `PrintDFS` beserta ADT stack buatan sendiri `Stack`, `CreateStack`, `StackKosong`, `Push`, dan `Pop` yang elemennya berisi alamat node. `PrintDFS` mereset visited semua node, lalu memasukkan node awal ke stack. Selama stack tidak kosong, satu node di-Pop, dan jika belum dikunjungi, node itu ditandai visited dan dicetak, lalu tetangganya yang belum dikunjungi dimasukkan ke stack. Stack bersifat LIFO, jadi tetangga dimasukkan lewat stack bantu T supaya urutannya terbalik, dan tetangga pertama pada list edge yang keluar lebih dulu. Dengan begitu hasilnya A B D H E F C G, sama dengan contoh di modul.

### 3. Buatlah prosedur untuk menampilkanhasil penelusuran DFS.
prosedur PrintBFS (Graph G, adrNode N);
#### a. File graph.h
```C++
#ifndef GRAPH_H
#define GRAPH_H

#include <iostream>
using namespace std;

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

typedef struct ElmAntri *adrAntri;

struct ElmAntri {
    adrNode info;
    adrAntri Next;
};

struct Stack {
    adrAntri Top;
};

struct Queue {
    adrAntri Head;
    adrAntri Tail;
};

void CreateGraph(Graph &G);
void InsertNode(Graph &G, infoGraph X);
adrNode FindNode(Graph G, infoGraph X);
void InsertEdge(adrNode dari, adrNode ke);
void ConnectNode(adrNode N1, adrNode N2);
void PrintInfoGraph(Graph G);

void CreateStack(Stack &S);
bool StackKosong(Stack S);
void Push(Stack &S, adrNode x);
adrNode Pop(Stack &S);
void PrintDFS(Graph G, adrNode N);

void CreateQueue(Queue &Q);
bool QueueKosong(Queue Q);
void Enqueue(Queue &Q, adrNode x);
adrNode Dequeue(Queue &Q);
void PrintBFS(Graph G, adrNode N);

#endif
```
#### b. File graph.cpp
```C++
#include "graph.h"

void CreateGraph(Graph &G) {
    G.first = NULL;
}

void InsertNode(Graph &G, infoGraph X) {
    adrNode P = new ElmNode;
    P->info = X;
    P->visited = 0;
    P->firstEdge = NULL;
    P->Next = NULL;
    if (G.first == NULL) {
        G.first = P;
    } else {
        adrNode Q = G.first;
        while (Q->Next != NULL) {
            Q = Q->Next;
        }
        Q->Next = P;
    }
}

adrNode FindNode(Graph G, infoGraph X) {
    adrNode P = G.first;
    while (P != NULL) {
        if (P->info == X) {
            return P;
        }
        P = P->Next;
    }
    return NULL;
}

void InsertEdge(adrNode dari, adrNode ke) {
    adrEdge E = new ElmEdge;
    E->Node = ke;
    E->Next = NULL;
    if (dari->firstEdge == NULL) {
        dari->firstEdge = E;
    } else {
        adrEdge Q = dari->firstEdge;
        while (Q->Next != NULL) {
            Q = Q->Next;
        }
        Q->Next = E;
    }
}

void ConnectNode(adrNode N1, adrNode N2) {
    if (N1 == NULL || N2 == NULL) {
        return;
    }
    InsertEdge(N1, N2);
    InsertEdge(N2, N1);
}

void PrintInfoGraph(Graph G) {
    adrNode P = G.first;
    while (P != NULL) {
        cout << "Node " << P->info << " terhubung ke:";
        adrEdge E = P->firstEdge;
        while (E != NULL) {
            cout << " " << E->Node->info;
            E = E->Next;
        }
        cout << endl;
        P = P->Next;
    }
}

void CreateStack(Stack &S) {
    S.Top = NULL;
}

bool StackKosong(Stack S) {
    return S.Top == NULL;
}

void Push(Stack &S, adrNode x) {
    adrAntri P = new ElmAntri;
    P->info = x;
    P->Next = S.Top;
    S.Top = P;
}

adrNode Pop(Stack &S) {
    adrAntri P = S.Top;
    adrNode x = P->info;
    S.Top = P->Next;
    delete P;
    return x;
}

void PrintDFS(Graph G, adrNode N) {
    if (N == NULL) {
        return;
    }
    adrNode P = G.first;
    while (P != NULL) {
        P->visited = 0;
        P = P->Next;
    }

    Stack S, T;
    CreateStack(S);
    Push(S, N);
    cout << "DFS :";
    while (!StackKosong(S)) {
        adrNode X = Pop(S);
        if (X->visited == 0) {
            X->visited = 1;
            cout << " " << X->info;
            CreateStack(T);
            adrEdge E = X->firstEdge;
            while (E != NULL) {
                if (E->Node->visited == 0) {
                    Push(T, E->Node);
                }
                E = E->Next;
            }
            while (!StackKosong(T)) {
                Push(S, Pop(T));
            }
        }
    }
    cout << endl;
}

void CreateQueue(Queue &Q) {
    Q.Head = NULL;
    Q.Tail = NULL;
}

bool QueueKosong(Queue Q) {
    return Q.Head == NULL;
}

void Enqueue(Queue &Q, adrNode x) {
    adrAntri P = new ElmAntri;
    P->info = x;
    P->Next = NULL;
    if (Q.Head == NULL) {
        Q.Head = P;
    } else {
        Q.Tail->Next = P;
    }
    Q.Tail = P;
}

adrNode Dequeue(Queue &Q) {
    adrAntri P = Q.Head;
    adrNode x = P->info;
    Q.Head = P->Next;
    if (Q.Head == NULL) {
        Q.Tail = NULL;
    }
    delete P;
    return x;
}

void PrintBFS(Graph G, adrNode N) {
    if (N == NULL) {
        return;
    }
    adrNode P = G.first;
    while (P != NULL) {
        P->visited = 0;
        P = P->Next;
    }

    Queue Q;
    CreateQueue(Q);
    N->visited = 1;
    Enqueue(Q, N);
    cout << "BFS :";
    while (!QueueKosong(Q)) {
        adrNode X = Dequeue(Q);
        cout << " " << X->info;
        adrEdge E = X->firstEdge;
        while (E != NULL) {
            if (E->Node->visited == 0) {
                E->Node->visited = 1;
                Enqueue(Q, E->Node);
            }
            E = E->Next;
        }
    }
    cout << endl;
}
```
#### c. File main.cpp
```C++
#include "graph.h"

int main() {
    Graph G;
    CreateGraph(G);

    for (char c = 'A'; c <= 'H'; c++) {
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

    PrintInfoGraph(G);

    PrintDFS(G, FindNode(G, 'A'));

    PrintBFS(G, FindNode(G, 'A'));
    return 0;
}
```
### Output Unguided 3 :

##### Output 1
![Screenshot Output Unguided 3](https://github.com/sarahmaulidya/109082530023_Sarah-Maulidya-Natasyah_Struktur-Data/blob/main/Modul-14/Screenshot_Output/Output-Unguided-3.png?raw=true)

Pada soal ini ditambahkan `PrintBFS` beserta ADT queue buatan sendiri `Queue`, `CreateQueue`, `QueueKosong`, `Enqueue`, dan `Dequeue`. `PrintBFS` mereset visited, menandai node awal, lalu memasukkannya ke queue. Selama queue tidak kosong, satu node di-Dequeue dan dicetak, kemudian semua tetangganya yang belum dikunjungi ditandai `visited` dan di-Enqueue. Queue bersifat FIFO, jadi node dikunjungi level demi level dan hasilnya A B C D E F G H, sama dengan contoh di modul. Node ditandai visited saat dimasukkan ke queue (bukan saat diambil), supaya tidak masuk queue dua kali.

## Kesimpulan
Dari praktikum ini dapat disimpulkan bahwa graph adalah struktur data yang terdiri dari node dan edge yang menghubungkan antar node. Pada praktikum ini graph direpresentasikan dengan multi linked list, yaitu list node yang masing-masing punya list edge ke node tetangganya. Pada graph tidak berarah, `ConnectNode` harus membuat edge di kedua node supaya hubungannya berlaku dua arah. Penelusuran graph dapat dilakukan dengan BFS dan DFS yang sama-sama memakai `visited` agar node tidak dikunjungi dua kali. BFS memakai queue (FIFO) sehingga node dikunjungi level demi level, sedangkan DFS memakai stack (LIFO) sehingga satu cabang ditelusuri sedalam mungkin dulu.

## Referensi
[1] Informatics Lab, "Modul 14: Graph," in Modul Praktikum Struktur Data. Bandung, Indonesia: Fakultas Informatika, Telkom University, n.d., pp. 102-111.
<br>[2] G. A. V. Pai, A Textbook of Data Structures and Algorithms 2: Mastering Nonlinear Data Structures. Hoboken, NJ, USA: Wiley-ISTE, 2023, doi: 10.1002/9781394192045.
<br>[3] T. H. Cormen, C. E. Leiserson, R. L. Rivest, and C. Stein, Introduction to Algorithms, 4th ed. Cambridge, MA, USA: MIT Press, 2022.