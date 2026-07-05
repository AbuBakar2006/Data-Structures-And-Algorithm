#include <iostream>

using namespace std;

class Node
{
public:
    int data;
    Node* next;

    Node(int val)
    {
        data = val;
        next = nullptr;
    }
};

class Queue
{
    Node* front;
    Node* rear;

public:
    Queue()
    {
        front = nullptr;
        rear = nullptr;
    }

    ~Queue()
    {
        while (!IsEmpty())
        {
            Dequeue();
        }
    }

    void Enqueue(int val)
    {
        Node* newNode = new Node(val);
        if (IsEmpty())
        {
            front = newNode;
            rear = newNode;
            cout << "Enqueued " << val << endl;
            return;
        }
        rear->next = newNode;
        rear = newNode;
        cout << "Enqueued " << val << endl;
    }

    void Dequeue()
    {
        if (IsEmpty())
        {
            cout << "Queue Underflow! Nothing to dequeue." << endl;
            return;
        }
        Node* temp = front;
        front = front->next;
        if (front == nullptr)
        {
            rear = nullptr;
        }
        cout << "Dequeued " << temp->data << endl;
        delete temp;
    }

    int Peek()
    {
        if (IsEmpty())
        {
            cout << "Queue is Empty." << endl;
            return -1;
        }
        return front->data;
    }

    bool IsEmpty()
    {
        return front == nullptr;
    }

    void Display()
    {
        if (IsEmpty())
        {
            cout << "Queue is Empty." << endl;
            return;
        }
        Node* temp = front;
        cout << "Queue elements: ";
        while (temp != nullptr)
        {
            cout << temp->data << " -> ";
            temp = temp->next;
        }
        cout << "null" << endl;
    }
};

int main()
{
    Queue q;
    int choice, val;
    do
    {
        cout << "\n1. Enqueue\n2. Dequeue\n3. Peek\n4. Display\n5. Exit\nEnter Your Choice: ";
        cin >> choice;
        if (choice == 5)
            break;
        switch (choice)
        {
        case 1:
            cout << "Enter Value to Enqueue: ";
            cin >> val;
            q.Enqueue(val);
            break;
        case 2:
            q.Dequeue();
            break;
        case 3:
            val = q.Peek();
            if (val != -1)
            {
                cout << "Front element is: " << val << endl;
            }
            break;
        case 4:
            q.Display();
            break;
        default:
            cout << "Invalid Choice!" << endl;
        }
        system("pause");
        system("cls");
    } while (true);
    return 0;
}
