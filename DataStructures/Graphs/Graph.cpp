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

class Graph
{
    int vertices;
    EdgeNode** adjacencyList;

public:
    Graph(int numVertices)
    {
        vertices = numVertices;
        adjacencyList = new EdgeNode*[vertices];
        for (int i = 0; i < vertices; i++)
        {
            adjacencyList[i] = nullptr;
        }
    }

    ~Graph()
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

    void Display()
    {
        cout << "Graph Adjacency List Representation:" << endl;
        for (int i = 0; i < vertices; i++)
        {
            cout << "Vertex " << i << " -> ";
            EdgeNode* temp = adjacencyList[i];
            while (temp != nullptr)
            {
                cout << temp->destination << " ";
                temp = temp->next;
            }
            cout << endl;
        }
    }
};

int main()
{
    int numVertices;
    cout << "Enter number of vertices in the graph: ";
    cin >> numVertices;
    Graph g(numVertices);

    int choice, source, destination;
    do
    {
        cout << "\n1. Add Edge\n2. Display Graph\n3. Exit\nEnter Your Choice: ";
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
            g.Display();
            break;
        default:
            cout << "Invalid Choice!" << endl;
        }
        system("pause");
        system("cls");
    } while (true);
    return 0;
}
