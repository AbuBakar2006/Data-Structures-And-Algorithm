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

class Stack
{
    Node* top;

public:
    Stack()
    {
        top = nullptr;
    }

    ~Stack()
    {
        while (!IsEmpty())
        {
            Pop();
        }
    }

    void Push(int val)
    {
        Node* newNode = new Node(val);
        newNode->next = top;
        top = newNode;
        cout << "Pushed " << val << " onto the stack." << endl;
    }

    void Pop()
    {
        if (IsEmpty())
        {
            cout << "Stack Underflow! Nothing to pop." << endl;
            return;
        }
        Node* temp = top;
        top = top->next;
        cout << "Popped " << temp->data << " from the stack." << endl;
        delete temp;
    }

    int Peek()
    {
        if (IsEmpty())
        {
            cout << "Stack is Empty." << endl;
            return -1;
        }
        return top->data;
    }

    bool IsEmpty()
    {
        return top == nullptr;
    }

    void Display()
    {
        if (IsEmpty())
        {
            cout << "Stack is Empty." << endl;
            return;
        }
        Node* temp = top;
        cout << "Stack elements (top to bottom): ";
        while (temp != nullptr)
        {
            cout << temp->data << " ";
            temp = temp->next;
        }
        cout << endl;
    }
};

int main()
{
    Stack s;
    int choice, val;
    do
    {
        cout << "\n1. Push\n2. Pop\n3. Peek\n4. Display\n5. Exit\nEnter Your Choice: ";
        cin >> choice;
        if (choice == 5)
            break;
        switch (choice)
        {
        case 1:
            cout << "Enter Value to Push: ";
            cin >> val;
            s.Push(val);
            break;
        case 2:
            s.Pop();
            break;
        case 3:
            val = s.Peek();
            if (val != -1)
            {
                cout << "Top element is: " << val << endl;
            }
            break;
        case 4:
            s.Display();
            break;
        default:
            cout << "Invalid Choice!" << endl;
        }
        system("pause");
        system("cls");
    } while (true);
    return 0;
}
