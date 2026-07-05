#include <iostream>

using namespace std;

const int infinity = 999999;

int MinimumDistance(int distance[], bool visited[], int vertices)
{
    int minimum = infinity;
    int minimumIndex = -1;

    for (int v = 0; v < vertices; v++)
    {
        if (!visited[v] && distance[v] <= minimum)
        {
            minimum = distance[v];
            minimumIndex = v;
        }
    }
    return minimumIndex;
}

void Dijkstra(int** graph, int source, int vertices)
{
    int* distance = new int[vertices];
    bool* visited = new bool[vertices];

    for (int i = 0; i < vertices; i++)
    {
        distance[i] = infinity;
        visited[i] = false;
    }

    distance[source] = 0;

    for (int count = 0; count < vertices - 1; count++)
    {
        int u = MinimumDistance(distance, visited, vertices);
        if (u == -1)
            break;
        visited[u] = true;

        for (int v = 0; v < vertices; v++)
        {
            if (!visited[v] && graph[u][v] && distance[u] != infinity && distance[u] + graph[u][v] < distance[v])
            {
                distance[v] = distance[u] + graph[u][v];
            }
        }
    }

    cout << "Vertex \t Distance from Source" << endl;
    for (int i = 0; i < vertices; i++)
    {
        if (distance[i] == infinity)
        {
            cout << i << " \t\t " << "INF" << endl;
        }
        else
        {
            cout << i << " \t\t " << distance[i] << endl;
        }
    }

    delete[] distance;
    delete[] visited;
}

int main()
{
    int vertices = 5;
    int** graph = new int*[vertices];
    for (int i = 0; i < vertices; i++)
    {
        graph[i] = new int[vertices];
        for (int j = 0; j < vertices; j++)
        {
            graph[i][j] = 0;
        }
    }

    graph[0][1] = 9;
    graph[0][2] = 6;
    graph[0][3] = 5;
    graph[0][4] = 3;
    graph[2][1] = 2;
    graph[2][3] = 4;

    Dijkstra(graph, 0, vertices);

    for (int i = 0; i < vertices; i++)
    {
        delete[] graph[i];
    }
    delete[] graph;

    return 0;
}
