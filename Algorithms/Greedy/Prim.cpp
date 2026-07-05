#include <iostream>

using namespace std;

const int infinity = 999999;

int MinimumKey(int key[], bool inMinimumSpanningTree[], int vertices)
{
    int minimum = infinity;
    int minimumIndex = -1;

    for (int v = 0; v < vertices; v++)
    {
        if (!inMinimumSpanningTree[v] && key[v] < minimum)
        {
            minimum = key[v];
            minimumIndex = v;
        }
    }
    return minimumIndex;
}

void PrimMinimumSpanningTree(int** graph, int vertices)
{
    int* parent = new int[vertices];
    int* key = new int[vertices];
    bool* inMinimumSpanningTree = new bool[vertices];

    for (int i = 0; i < vertices; i++)
    {
        key[i] = infinity;
        inMinimumSpanningTree[i] = false;
    }

    key[0] = 0;
    parent[0] = -1;

    for (int count = 0; count < vertices - 1; count++)
    {
        int u = MinimumKey(key, inMinimumSpanningTree, vertices);
        if (u == -1)
            break;
        inMinimumSpanningTree[u] = true;

        for (int v = 0; v < vertices; v++)
        {
            if (graph[u][v] && !inMinimumSpanningTree[v] && graph[u][v] < key[v])
            {
                parent[v] = u;
                key[v] = graph[u][v];
            }
        }
    }

    int totalWeight = 0;
    cout << "Edges in the Minimum Spanning Tree (Prim's):" << endl;
    for (int i = 1; i < vertices; i++)
    {
        cout << parent[i] << " -- " << i << " == " << graph[i][parent[i]] << endl;
        totalWeight += graph[i][parent[i]];
    }
    cout << "Total Weight of MST: " << totalWeight << endl;

    delete[] parent;
    delete[] key;
    delete[] inMinimumSpanningTree;
}

int main()
{
    int vertices = 6;
    int** graph = new int*[vertices];
    for (int i = 0; i < vertices; i++)
    {
        graph[i] = new int[vertices];
        for (int j = 0; j < vertices; j++)
        {
            graph[i][j] = 0;
        }
    }

    graph[0][1] = 4; graph[1][0] = 4;
    graph[0][2] = 4; graph[2][0] = 4;
    graph[1][2] = 2; graph[2][1] = 2;
    graph[2][3] = 3; graph[3][2] = 3;
    graph[2][4] = 4; graph[4][2] = 4;
    graph[2][5] = 2; graph[5][2] = 2;
    graph[3][4] = 3; graph[4][3] = 3;
    graph[4][5] = 3; graph[5][4] = 3;

    PrimMinimumSpanningTree(graph, vertices);

    for (int i = 0; i < vertices; i++)
    {
        delete[] graph[i];
    }
    delete[] graph;

    return 0;
}
