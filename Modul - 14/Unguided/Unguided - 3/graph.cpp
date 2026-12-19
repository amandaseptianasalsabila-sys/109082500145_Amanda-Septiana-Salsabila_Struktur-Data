#include "graph.h"
#include <queue>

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

void PrintBFS(Graph G, adrNode N)
{
    ResetVisited(G);

    if (N == NULL)
    {
        return;
    }

    queue<adrNode> Q;
    Q.push(N);
    N->visited = 1;

    while (!Q.empty())
    {
        adrNode nodeBantu = Q.front();
        Q.pop();
        cout << nodeBantu->info << " ";

        adrEdge edgeBantu = nodeBantu->firstEdge;
        while (edgeBantu != NULL)
        {
            if (edgeBantu->Node->visited == 0)
            {
                edgeBantu->Node->visited = 1;
                Q.push(edgeBantu->Node);
            }
            edgeBantu = edgeBantu->Next;
        }
    }
    cout << endl;
}