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