#include <iostream>

using namespace std;

struct Edge
{
    int source;
    int destination;
    int weight;
};

void SortEdges(Edge edges[], int numEdges)
{
    for (int i = 0; i < numEdges - 1; i++)
    {
        for (int j = 0; j < numEdges - i - 1; j++)
        {
            if (edges[j].weight > edges[j + 1].weight)
            {
                Edge temp = edges[j];
                edges[j] = edges[j + 1];
                edges[j + 1] = temp;
            }
        }
    }
}

class DisjointSetUnion
{
    int* parent;
    int* rank;
    int size;

public:
    DisjointSetUnion(int elements)
    {
        size = elements;
        parent = new int[size];
        rank = new int[size];
        for (int i = 0; i < size; i++)
        {
            parent[i] = i;
            rank[i] = 0;
        }
    }

    ~DisjointSetUnion()
    {
        delete[] parent;
        delete[] rank;
    }

    int Find(int element)
    {
        if (parent[element] == element)
            return element;
        return parent[element] = Find(parent[element]);
    }

    bool Unite(int first, int second)
    {
        int rootFirst = Find(first);
        int rootSecond = Find(second);

        if (rootFirst != rootSecond)
        {
            if (rank[rootFirst] < rank[rootSecond])
            {
                parent[rootFirst] = rootSecond;
            }
            else if (rank[rootFirst] > rank[rootSecond])
            {
                parent[rootSecond] = rootFirst;
            }
            else
            {
                parent[rootSecond] = rootFirst;
                rank[rootFirst]++;
            }
            return true;
        }
        return false;
    }
};

void KruskalMinimumSpanningTree(Edge edges[], int numEdges, int vertices)
{
    SortEdges(edges, numEdges);

    DisjointSetUnion dsu(vertices);
    Edge* mst = new Edge[vertices - 1];
    int mstEdgeCount = 0;
    int totalWeight = 0;

    for (int i = 0; i < numEdges && mstEdgeCount < vertices - 1; i++)
    {
        Edge nextEdge = edges[i];
        if (dsu.Unite(nextEdge.source, nextEdge.destination))
        {
            mst[mstEdgeCount++] = nextEdge;
            totalWeight += nextEdge.weight;
        }
    }

    cout << "Edges in the Minimum Spanning Tree (Kruskal's):" << endl;
    for (int i = 0; i < mstEdgeCount; i++)
    {
        cout << mst[i].source << " -- " << mst[i].destination << " == " << mst[i].weight << endl;
    }
    cout << "Total Weight of MST: " << totalWeight << endl;

    delete[] mst;
}

int main()
{
    int vertices = 6;
    int numEdges = 9;
    Edge* edges = new Edge[numEdges];

    edges[0] = {0, 1, 4};
    edges[1] = {0, 2, 4};
    edges[2] = {1, 2, 2};
    edges[3] = {1, 0, 4};
    edges[4] = {2, 3, 3};
    edges[5] = {2, 4, 4};
    edges[6] = {2, 5, 2};
    edges[7] = {3, 4, 3};
    edges[8] = {4, 5, 3};

    KruskalMinimumSpanningTree(edges, numEdges, vertices);

    delete[] edges;
    return 0;
}
