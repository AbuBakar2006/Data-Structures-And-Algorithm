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

class GraphDFS
{
    int vertices;
    EdgeNode** adjacencyList;

    void DFSUtil(int vertex, bool visited[])
    {
        visited[vertex] = true;
        cout << vertex << " ";

        EdgeNode* temp = adjacencyList[vertex];
        while (temp != nullptr)
        {
            int connectedVertex = temp->destination;
            if (!visited[connectedVertex])
            {
                DFSUtil(connectedVertex, visited);
            }
            temp = temp->next;
        }
    }

public:
    GraphDFS(int numVertices)
    {
        vertices = numVertices;
        adjacencyList = new EdgeNode*[vertices];
        for (int i = 0; i < vertices; i++)
        {
            adjacencyList[i] = nullptr;
        }
    }

    ~GraphDFS()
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

    void DFS(int startVertex)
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

        cout << "DFS starting from vertex " << startVertex << ": ";
        DFSUtil(startVertex, visited);
        cout << endl;

        delete[] visited;
    }
};

int main()
{
    int numVertices;
    cout << "Enter number of vertices in the graph: ";
    cin >> numVertices;
    GraphDFS g(numVertices);

    int choice, source, destination, startVertex;
    do
    {
        cout << "\n1. Add Edge\n2. Perform DFS\n3. Exit\nEnter Your Choice: ";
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
            cout << "Enter Start Vertex for DFS: ";
            cin >> startVertex;
            g.DFS(startVertex);
            break;
        default:
            cout << "Invalid Choice!" << endl;
        }
        system("pause");
        system("cls");
    } while (true);
    return 0;
}
