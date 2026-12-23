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