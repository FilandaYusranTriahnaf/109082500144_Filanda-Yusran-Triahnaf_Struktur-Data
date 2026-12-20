# <h1 align="center">Laporan Praktikum Modul 14 - Struktur Data</h1>
<p align="center">Filanda Yusran Triahnaf - 109082500144</p>

## Dasar Teori
### A. Graph
Graph terdiri atas himpunan simpul (node/vertex) dan sisi (edge) yang menghubungkan simpul-simpul tersebut.
### B. Penelusuran DFS (Depth-First Search)
Algoritma penelusuran graph yang menelusuri satu cabang sedalam mungkin sebelum melakukan backtrack ke cabang lain.
### C. Penelusuran BFS (Breadth-First Search)
Algoritma penelusuran graph yang mengunjungi simpul lapis demi lapis (berdasarkan jarak/kedalaman terdekat dari simpul awal) menggunakan struktur queue (FIFO) dan penanda visited untuk mencegah kunjungan ganda.

## Guided Modul 14

### 1. graph.h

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

penjelasan singkat guided 1 :
Mendefinisikan tipe data infoGraph (char), pointer adrNode dan adrEdge, struktur ElmNode (menyimpan info, visited, firstEdge, Next), ElmEdge (menyimpan Node dan Next), Graph (menyimpan First), serta prototipe fungsi/prosedur pengelolaan graph dan traversal (PrintBFS, PrintDFS).

### 2. graph.cpp

#include "graph.h"    ubah guided untuk tidak pakai library queue dan stack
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


penjelasan singkat guided 2 :
Mengimplementasikan operasi dasar ADT graph: inisialisasi (CreateGraph), alokasi node/edge, penambahan simpul (InsertNode), pencarian simpul (FindNode), penghubungan dua arah (ConnectNode), pemutusan hubungan (DisconnectNode), penghapusan simpul beserta seluruh edge terkait (DeleteNode), pencetakan adjacency list (PrintInfoGraph), reset status visited, serta traversal PrintBFS dan PrintDFS (dengan queue/stack manual jika tanpa library tambahan).


### 3. main.cpp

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

penjelasan singkat guided 3 :
Menguji alur ADT graph dengan membentuk simpul A–F beserta sisi-sisinya, menampilkan list dan hasil BFS serta DFS dari simpul A, lalu menghapus simpul E dan menampilkan kembali list serta hasil setelah penghapusan.

## Unguided 

### 1. Buatlah ADT Graph tidak berarah file “graph.h”, Buatlah implementasi ADT Graph pada file “graph.cpp” dan cobalah hasil implementasi ADT pada file “main.cpp”

graph.h
#ifndef GRAPH_H
#define GRAPH_H

#include <iostream>

using namespace std;

typedef char infoGraph;
typedef struct ElmNode* adrNode;
typedef struct ElmEdge* adrEdge;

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
adrNode AllocateNode(infoGraph X);
adrEdge AllocateEdge(adrNode N);
adrNode FindNode(Graph G, infoGraph X);
void InsertNode(Graph &G, infoGraph X);
void ConnectNode(adrNode N1, adrNode N2);
void PrintInfoGraph(Graph G);

#endif


graph.cpp
#include "graph.h"

void CreateGraph(Graph &G) {
    G.first = nullptr;
}

adrNode AllocateNode(infoGraph X) {
    adrNode P = new ElmNode;
    P->info = X;
    P->visited = 0;
    P->firstEdge = nullptr;
    P->Next = nullptr;
    return P;
}

adrEdge AllocateEdge(adrNode N) {
    adrEdge E = new ElmEdge;
    E->Node = N;
    E->Next = nullptr;
    return E;
}

adrNode FindNode(Graph G, infoGraph X) {
    adrNode P = G.first;
    while (P != nullptr) {
        if (P->info == X) {
            return P;
        }
        P = P->Next;
    }
    return nullptr;
}

void InsertNode(Graph &G, infoGraph X) {
    if (FindNode(G, X) != nullptr) {
        return; 
    }

    adrNode P = AllocateNode(X);
    if (G.first == nullptr) {
        G.first = P;
    } else {
        adrNode last = G.first;
        while (last->Next != nullptr) {
            last = last->Next;
        }
        last->Next = P;
    }
}

static void AddDirectedEdge(adrNode origin, adrNode target) {
    if (origin == nullptr || target == nullptr) {
        return;
    }

    adrEdge curr = origin->firstEdge;
    while (curr != nullptr) {
        if (curr->Node == target) {
            return;
        }
        curr = curr->Next;
    }

    adrEdge newEdge = AllocateEdge(target);
    if (origin->firstEdge == nullptr) {
        origin->firstEdge = newEdge;
    } else {
        curr = origin->firstEdge;
        while (curr->Next != nullptr) {
            curr = curr->Next;
        }
        curr->Next = newEdge;
    }
}

void ConnectNode(adrNode N1, adrNode N2) {
    if (N1 == nullptr || N2 == nullptr) {
        return;
    }
    AddDirectedEdge(N1, N2);
    if (N1 != N2) {
        AddDirectedEdge(N2, N1);
    }
}

void PrintInfoGraph(Graph G) {
    adrNode P = G.first;
    if (P == nullptr) {
        cout << "Graph kosong." << endl;
        return;
    }

    while (P != nullptr) {
        cout << "Node " << P->info << " terhubung ke: ";
        adrEdge E = P->firstEdge;
        if (E == nullptr) {
            cout << "(tidak ada)";
        } else {
            while (E != nullptr) {
                cout << E->Node->info;
                if (E->Next != nullptr) {
                    cout << ", ";
                }
                E = E->Next;
            }
        }
        cout << endl;
        P = P->Next;
    }
}


main.cpp
#include "graph.h"

int main() {
    Graph G;
    CreateGraph(G);

    char nodes[] = {'A', 'B', 'C', 'D', 'E', 'F', 'G', 'H'};
    for (char c : nodes) {
        InsertNode(G, c);
    }

    adrNode A = FindNode(G, 'A');
    adrNode B = FindNode(G, 'B');
    adrNode C = FindNode(G, 'C');
    adrNode D = FindNode(G, 'D');
    adrNode E = FindNode(G, 'E');
    adrNode F = FindNode(G, 'F');
    adrNode G_node = FindNode(G, 'G');
    adrNode H = FindNode(G, 'H');

    ConnectNode(A, B);
    ConnectNode(A, C);

    ConnectNode(B, D);
    ConnectNode(B, E);

    ConnectNode(C, F);
    ConnectNode(C, G_node);

    ConnectNode(D, H);
    ConnectNode(E, H);
    ConnectNode(F, H);
    ConnectNode(G_node, H);

    PrintInfoGraph(G);

    return 0;
}


### Output Unguided 1 :


<img width="1920" height="1080" alt="no1" src="https://github.com/user-attachments/assets/2fa6d678-084b-421a-9f64-b6c5a9e4ff6d" />




penjelasan unguided 1 :
Mengimplementasikan ADT undirected graph pada graph.h dan graph.cpp (CreateGraph, InsertNode, ConnectNode dua arah, PrintInfoGraph), kemudian mengujinya di main.cpp dengan membentuk graph simpul A–H dan sisi-sisi sesuai gambar lalu menampilkan daftar tiap simpul.

### 2. Buatlah prosedur untuk menampilkanhasil penelusuran DFS.

graph.h
#ifndef GRAPH_H
#define GRAPH_H

#include <iostream>

using namespace std;

typedef char infoGraph;
typedef struct ElmNode* adrNode;
typedef struct ElmEdge* adrEdge;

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
adrNode AllocateNode(infoGraph X);
adrEdge AllocateEdge(adrNode N);
adrNode FindNode(Graph G, infoGraph X);
void InsertNode(Graph &G, infoGraph X);
void ConnectNode(adrNode N1, adrNode N2);
void PrintInfoGraph(Graph G);
void ResetVisited(Graph G);
void PrintDFS(Graph G, adrNode N);

#endif


graph.cpp
#include "graph.h"

void CreateGraph(Graph &G) {
    G.first = nullptr;
}

adrNode AllocateNode(infoGraph X) {
    adrNode P = new ElmNode;
    P->info = X;
    P->visited = 0;
    P->firstEdge = nullptr;
    P->Next = nullptr;
    return P;
}

adrEdge AllocateEdge(adrNode N) {
    adrEdge E = new ElmEdge;
    E->Node = N;
    E->Next = nullptr;
    return E;
}

adrNode FindNode(Graph G, infoGraph X) {
    adrNode P = G.first;
    while (P != nullptr) {
        if (P->info == X) {
            return P;
        }
        P = P->Next;
    }
    return nullptr;
}

void InsertNode(Graph &G, infoGraph X) {
    if (FindNode(G, X) != nullptr) {
        return; 
    }

    adrNode P = AllocateNode(X);
    if (G.first == nullptr) {
        G.first = P;
    } else {
        adrNode last = G.first;
        while (last->Next != nullptr) {
            last = last->Next;
        }
        last->Next = P;
    }
}

static void AddDirectedEdge(adrNode origin, adrNode target) {
    if (origin == nullptr || target == nullptr) {
        return;
    }

    adrEdge curr = origin->firstEdge;
    while (curr != nullptr) {
        if (curr->Node == target) {
            return;
        }
        curr = curr->Next;
    }

    adrEdge newEdge = AllocateEdge(target);
    if (origin->firstEdge == nullptr) {
        origin->firstEdge = newEdge;
    } else {
        curr = origin->firstEdge;
        while (curr->Next != nullptr) {
            curr = curr->Next;
        }
        curr->Next = newEdge;
    }
}

void ConnectNode(adrNode N1, adrNode N2) {
    if (N1 == nullptr || N2 == nullptr) {
        return;
    }
    AddDirectedEdge(N1, N2);
    if (N1 != N2) {
        AddDirectedEdge(N2, N1);
    }
}

void PrintInfoGraph(Graph G) {
    adrNode P = G.first;
    if (P == nullptr) {
        cout << "Graph kosong." << endl;
        return;
    }

    while (P != nullptr) {
        cout << "Node " << P->info << " terhubung ke: ";
        adrEdge E = P->firstEdge;
        if (E == nullptr) {
            cout << "(tidak ada)";
        } else {
            while (E != nullptr) {
                cout << E->Node->info;
                if (E->Next != nullptr) {
                    cout << ", ";
                }
                E = E->Next;
            }
        }
        cout << endl;
        P = P->Next;
    }
}

void ResetVisited(Graph G) {
    adrNode P = G.first;
    while (P != nullptr) {
        P->visited = 0;
        P = P->Next;
    }
}

static void DFSRecursive(adrNode N) {
    if (N == nullptr || N->visited == 1) {
        return;
    }

    N->visited = 1;
    cout << N->info << " ";

    adrEdge E = N->firstEdge;
    while (E != nullptr) {
        if (E->Node != nullptr && E->Node->visited == 0) {
            DFSRecursive(E->Node);
        }
        E = E->Next;
    }
}

void PrintDFS(Graph G, adrNode N) {
    if (G.first == nullptr || N == nullptr) {
        cout << "Graph atau node awal kosong." << endl;
        return;
    }

    ResetVisited(G);
    cout << "Hasil DFS mulai dari node " << N->info << ": ";
    DFSRecursive(N);
    cout << endl;
}


main.cpp
#include "graph.h"

int main() {
    Graph G;
    CreateGraph(G);

    char nodes[] = {'A', 'B', 'C', 'D', 'E', 'F', 'G', 'H'};
    for (char c : nodes) {
        InsertNode(G, c);
    }

    adrNode A = FindNode(G, 'A');
    adrNode B = FindNode(G, 'B');
    adrNode C = FindNode(G, 'C');
    adrNode D = FindNode(G, 'D');
    adrNode E = FindNode(G, 'E');
    adrNode F = FindNode(G, 'F');
    adrNode G_node = FindNode(G, 'G');
    adrNode H = FindNode(G, 'H');

    ConnectNode(A, B);
    ConnectNode(A, C);

    ConnectNode(B, D);
    ConnectNode(B, E);

    ConnectNode(C, F);
    ConnectNode(C, G_node);

    ConnectNode(D, H);
    ConnectNode(E, H);
    ConnectNode(F, H);
    ConnectNode(G_node, H);

    PrintInfoGraph(G);
    PrintDFS(G, A);

    return 0;
}

### Output Unguided 2 :


<img width="1920" height="1080" alt="no2" src="https://github.com/user-attachments/assets/72ae548c-bff9-4894-8ff1-39b8278f2618" />



penjelasan unguided 2 :
Menambahkan ResetVisited dan PrintDFS (melalui penelusuran rekursif berbasis status visited) pada graph.h dan graph.cpp, serta memanggil PrintDFS(G, A) pada main.cpp untuk menampilkan urutan kunjungan DFS mulai dari simpul A.

### 3. Buatlah prosedur untuk menampilkanhasil penelusuran DFS. prosedur PrintBFS (Graph G, adrNode N)

graph.h
#ifndef GRAPH_H
#define GRAPH_H

#include <iostream>

using namespace std;

typedef char infoGraph;
typedef struct ElmNode* adrNode;
typedef struct ElmEdge* adrEdge;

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
adrNode AllocateNode(infoGraph X);
adrEdge AllocateEdge(adrNode N);
adrNode FindNode(Graph G, infoGraph X);
void InsertNode(Graph &G, infoGraph X);
void ConnectNode(adrNode N1, adrNode N2);
void PrintInfoGraph(Graph G);
void ResetVisited(Graph G);
void PrintDFS(Graph G, adrNode N);
void PrintBFS(Graph G, adrNode N);

#endif


graph.cpp
#include "graph.h"

void CreateGraph(Graph &G) {
    G.first = nullptr;
}

adrNode AllocateNode(infoGraph X) {
    adrNode P = new ElmNode;
    P->info = X;
    P->visited = 0;
    P->firstEdge = nullptr;
    P->Next = nullptr;
    return P;
}

adrEdge AllocateEdge(adrNode N) {
    adrEdge E = new ElmEdge;
    E->Node = N;
    E->Next = nullptr;
    return E;
}

adrNode FindNode(Graph G, infoGraph X) {
    adrNode P = G.first;
    while (P != nullptr) {
        if (P->info == X) {
            return P;
        }
        P = P->Next;
    }
    return nullptr;
}

void InsertNode(Graph &G, infoGraph X) {
    if (FindNode(G, X) != nullptr) {
        return;
    }

    adrNode P = AllocateNode(X);
    if (G.first == nullptr) {
        G.first = P;
    } else {
        adrNode last = G.first;
        while (last->Next != nullptr) {
            last = last->Next;
        }
        last->Next = P;
    }
}

static void AddDirectedEdge(adrNode origin, adrNode target) {
    if (origin == nullptr || target == nullptr) {
        return;
    }

    adrEdge curr = origin->firstEdge;
    while (curr != nullptr) {
        if (curr->Node == target) {
            return;
        }
        curr = curr->Next;
    }

    adrEdge newEdge = AllocateEdge(target);
    if (origin->firstEdge == nullptr) {
        origin->firstEdge = newEdge;
    } else {
        curr = origin->firstEdge;
        while (curr->Next != nullptr) {
            curr = curr->Next;
        }
        curr->Next = newEdge;
    }
}

void ConnectNode(adrNode N1, adrNode N2) {
    if (N1 == nullptr || N2 == nullptr) {
        return;
    }
    AddDirectedEdge(N1, N2);
    if (N1 != N2) {
        AddDirectedEdge(N2, N1);
    }
}

void PrintInfoGraph(Graph G) {
    adrNode P = G.first;
    if (P == nullptr) {
        cout << "Graph kosong." << endl;
        return;
    }

    while (P != nullptr) {
        cout << "Node " << P->info << " terhubung ke: ";
        adrEdge E = P->firstEdge;
        if (E == nullptr) {
            cout << "(tidak ada)";
        } else {
            while (E != nullptr) {
                cout << E->Node->info;
                if (E->Next != nullptr) {
                    cout << ", ";
                }
                E = E->Next;
            }
        }
        cout << endl;
        P = P->Next;
    }
}

void ResetVisited(Graph G) {
    adrNode P = G.first;
    while (P != nullptr) {
        P->visited = 0;
        P = P->Next;
    }
}

static void DFSRecursive(adrNode N) {
    if (N == nullptr || N->visited == 1) {
        return;
    }

    N->visited = 1;
    cout << N->info << " ";

    adrEdge E = N->firstEdge;
    while (E != nullptr) {
        if (E->Node != nullptr && E->Node->visited == 0) {
            DFSRecursive(E->Node);
        }
        E = E->Next;
    }
}

void PrintDFS(Graph G, adrNode N) {
    if (G.first == nullptr || N == nullptr) {
        cout << "Graph atau node awal kosong." << endl;
        return;
    }

    ResetVisited(G);
    cout << "Hasil DFS mulai dari node " << N->info << ": ";
    DFSRecursive(N);
    cout << endl;
}

void PrintBFS(Graph G, adrNode N) {
    if (G.first == nullptr || N == nullptr) {
        cout << "Graph atau node awal kosong." << endl;
        return;
    }

    ResetVisited(G);

    const int MAX_QUEUE = 100;
    adrNode queue[MAX_QUEUE];
    int front = 0;
    int rear = 0;

    N->visited = 1;
    queue[rear++] = N;

    cout << "Hasil BFS mulai dari node " << N->info << ": ";

    while (front < rear) {
        adrNode curr = queue[front++];
        cout << curr->info << " ";

        adrEdge E = curr->firstEdge;
        while (E != nullptr) {
            if (E->Node != nullptr && E->Node->visited == 0 && rear < MAX_QUEUE) {
                E->Node->visited = 1;
                queue[rear++] = E->Node;
            }
            E = E->Next;
        }
    }

    cout << endl;
}


main.cpp
#include "graph.h"

int main() {
    Graph G;
    CreateGraph(G);

    char nodes[] = {'A', 'B', 'C', 'D', 'E', 'F', 'G', 'H'};
    for (char c : nodes) {
        InsertNode(G, c);
    }

    adrNode A = FindNode(G, 'A');
    adrNode B = FindNode(G, 'B');
    adrNode C = FindNode(G, 'C');
    adrNode D = FindNode(G, 'D');
    adrNode E = FindNode(G, 'E');
    adrNode F = FindNode(G, 'F');
    adrNode G_node = FindNode(G, 'G');
    adrNode H = FindNode(G, 'H');

    ConnectNode(A, B);
    ConnectNode(A, C);

    ConnectNode(B, D);
    ConnectNode(B, E);

    ConnectNode(C, F);
    ConnectNode(C, G_node);

    ConnectNode(D, H);
    ConnectNode(E, H);
    ConnectNode(F, H);
    ConnectNode(G_node, H);

    PrintInfoGraph(G);
    cout << endl;
    PrintDFS(G, A);
    PrintBFS(G, A);

    return 0;
}


### Output Unguided 3 :

<img width="1920" height="1080" alt="no2" src="https://github.com/user-attachments/assets/f90e803c-78c8-4647-b166-905571ae7aa6" />
<img width="1920" height="1080" alt="no3" src="https://github.com/user-attachments/assets/03e08747-7d27-401d-9aca-f8d159827f4d" />



penjelasan unguided 3 :
Menambahkan prosedur PrintBFS(Graph G, adrNode N) pada graph.h dan graph.cpp menggunakan antrean (queue) berbasis array manual tanpa library tambahan selain <iostream>, lalu mengujinya di main.cpp bersama PrintInfoGraph dan PrintDFS.

## Kesimpulan
Representasi adjacency list dengan linked list simpul dan sisi memudahkan penambahan simpul, penghubungan dua arah pada undirected graph, serta penghapusan simpul beserta edge terkait secara dinamis.

Atribut visited sangat penting pada penelusuran graph (DFS maupun BFS) agar tidak terjadi infinite loop atau kunjungan berulang pada graph yang memiliki siklus.

DFS menelusuri jalur sedalam mungkin terlebih dahulu, sedangkan BFS menelusuri simpul secara melebar per tingkat; keduanya dapat diimplementasikan baik dengan library standar maupun struktur data manual berbasis array/rekursi.
