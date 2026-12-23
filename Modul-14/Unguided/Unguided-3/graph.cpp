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