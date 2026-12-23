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