#include <iostream>

using namespace std;

struct EdgeNode
{
    int destination;
    EdgeNode* next;

    EdgeNode(int dest)
    {
        destination = dest;
        next = nullptr;
    }
};

class GraphBFS
{
    int vertices;
    EdgeNode** adjacencyList;

public:
    GraphBFS(int numVertices)
    {
        vertices = numVertices;
        adjacencyList = new EdgeNode*[vertices];
        for (int i = 0; i < vertices; i++)
        {
            adjacencyList[i] = nullptr;
        }
    }

    ~GraphBFS()
    {
        for (int i = 0; i < vertices; i++)
        {
            EdgeNode* temp = adjacencyList[i];
            while (temp != nullptr)
            {
                EdgeNode* toDelete = temp;
                temp = temp->next;
                delete toDelete;
            }
        }
        delete[] adjacencyList;
    }

    void AddEdge(int source, int destination)
    {
        if (source < 0 || source >= vertices || destination < 0 || destination >= vertices)
        {
            cout << "Invalid vertices!" << endl;
            return;
        }
        EdgeNode* newNode1 = new EdgeNode(destination);
        newNode1->next = adjacencyList[source];
        adjacencyList[source] = newNode1;

        EdgeNode* newNode2 = new EdgeNode(source);
        newNode2->next = adjacencyList[destination];
        adjacencyList[destination] = newNode2;
        cout << "Edge added between " << source << " and " << destination << endl;
    }

    void BFS(int startVertex)
    {
        if (startVertex < 0 || startVertex >= vertices)
        {
            cout << "Invalid start vertex!" << endl;
            return;
        }
        bool* visited = new bool[vertices];
        for (int i = 0; i < vertices; i++)
        {
            visited[i] = false;
        }

        int* queue = new int[vertices];
        int front = 0;
        int rear = 0;

        visited[startVertex] = true;
        queue[rear++] = startVertex;

        cout << "BFS starting from vertex " << startVertex << ": ";
        while (front < rear)
        {
            int currentVertex = queue[front++];
            cout << currentVertex << " ";

            EdgeNode* temp = adjacencyList[currentVertex];
            while (temp != nullptr)
            {
                int connectedVertex = temp->destination;
                if (!visited[connectedVertex])
                {
                    visited[connectedVertex] = true;
                    queue[rear++] = connectedVertex;
                }
                temp = temp->next;
            }
        }
        cout << endl;

        delete[] visited;
        delete[] queue;
    }
};

int main()
{
    int numVertices;
    cout << "Enter number of vertices in the graph: ";
    cin >> numVertices;
    GraphBFS g(numVertices);

    int choice, source, destination, startVertex;
    do
    {
        cout << "\n1. Add Edge\n2. Perform BFS\n3. Exit\nEnter Your Choice: ";
        cin >> choice;
        if (choice == 3)
            break;
        switch (choice)
        {
        case 1:
            cout << "Enter Source Vertex: ";
            cin >> source;
            cout << "Enter Destination Vertex: ";
            cin >> destination;
            g.AddEdge(source, destination);
            break;
        case 2:
            cout << "Enter Start Vertex for BFS: ";
            cin >> startVertex;
            g.BFS(startVertex);
            break;
        default:
            cout << "Invalid Choice!" << endl;
        }
        system("pause");
        system("cls");
    } while (true);
    return 0;
}
