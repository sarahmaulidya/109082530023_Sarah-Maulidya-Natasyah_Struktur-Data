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