#include <iostream>
using namespace std;

class Node
{
public:
    int data;
    Node *next;
    Node *prev;

    Node(int val)
    {
        data = val;
        next = nullptr;
        prev = nullptr;
    }
};

class DoublyCircularLinkedList
{
    Node *head;
    Node *tail;

public:
    DoublyCircularLinkedList()
    {
        head = nullptr;
        tail = nullptr;
    }

    ~DoublyCircularLinkedList()
    {
        if (head == nullptr)
        {
            return;
        }
        if (tail != nullptr)
        {
            tail->next = nullptr;
        }
        Node *temp = head;
        while (temp != nullptr)
        {
            Node *next = temp->next;
            delete temp;
            temp = next;
        }
    }

    void InsertNode(int val);
    void InsertNodeAtIndex(int index, int val);
    void DeleteNode(int val);
    void DeleteNodeAtIndex(int index);
    void UpdateNode(int val, int NewVal);
    void UpdateNodeAtIndex(int index, int NewVal);
    void DisplayList();
};

void DoublyCircularLinkedList::InsertNode(int val)
{
    Node *newNode = new Node(val);
    if (head == nullptr)
    {
        head = newNode;
        tail = newNode;
        head->next = head;
        head->prev = head;
        return;
    }

    tail->next = newNode;
    newNode->next = head;
    newNode->prev = tail;
    head->prev = newNode;
    tail = newNode;
}

void DoublyCircularLinkedList::InsertNodeAtIndex(int index, int val)
{
    if (head == nullptr)
    {
        if (index != 0)
        {
            cout << "List is Empty. Index Out of Bound" << endl;
            return;
        }
        head = new Node(val);
        head->next = head;
        head->prev = head;
        tail = head;
        cout << "Node Inserted Successfully!" << endl;
        return;
    }

    if (index < 0)
    {
        cout << "Invalid Index" << endl;
        return;
    }

    if (index == 0)
    {
        Node *newNode = new Node(val);
        newNode->next = head;
        newNode->prev = tail;
        head->prev = newNode;
        tail->next = newNode;
        head = newNode;

        cout << "Node Inserted Successfully!";
        return;
    }

    Node *temp = head;
    int count = 0;
    while (count < index - 1)
    {
        temp = temp->next;
        count++;
        if (temp == head)
        {
            cout << "Index Out of Bound!" << endl;
            return;
        }
    }

    Node *newNode = new Node(val);
    newNode->next = temp->next;
    newNode->prev = temp;
    temp->next = newNode;
    newNode->next->prev = newNode;
    if (temp == tail)
    {
        tail = newNode;
    }
    cout << "Node Inserted Successfully!" << endl;
}

void DoublyCircularLinkedList::DeleteNode(int val)
{
    if (head == nullptr)
    {
        cout << "List is Empty";
        return;
    }

    if (head->next == head)
    {
        if (head->data == val)
        {
            delete head;
            head = nullptr;
            tail = nullptr;
            cout << "Node Deleted Successfully!" << endl;
        }
        else
        {
            cout << "Value not found." << endl;
        }
        return;
    }

    while (head != nullptr && head->data == val)
    {
        if (head->next == head)
        {
            delete head;
            head = nullptr;
            tail = nullptr;
            return;
        }

        Node *Del = head;
        tail->next = head->next;
        head = head->next;
        head->prev = tail;

        delete Del;
    }

    if (head == nullptr)
    {
        return;
    }

    Node *temp = head;
    while (temp->next != head)
    {
        if (temp->next->data == val)
        {
            Node *Del = temp->next;
            if (Del == tail)
            {
                tail = temp;
            }

            temp->next = Del->next;
            temp->next->prev = temp;
            delete Del;
        }
        else
        {
            temp = temp->next;
        }
    }
    cout << "Node(s) Deleted Successfully!" << endl;
}

void DoublyCircularLinkedList::DeleteNodeAtIndex(int index)
{
    if (head == nullptr)
    {
        cout << "List is Empty" << endl;
        return;
    }

    if (index < 0)
    {
        cout << "Invalid Index!" << endl;
        return;
    }

    if (index == 0)
    {
        Node *Del = head;
        if (head == tail)
        {
            head = nullptr;
            tail = nullptr;
        }
        else
        {
            head = head->next;
            head->prev = tail;
            tail->next = head;
        }
        delete Del;
        cout << "Node Deleted Successfully!" << endl;
        return;
    }

    Node *temp = head;
    int count = 0;
    while (count < index - 1)
    {
        temp = temp->next;
        count++;
        if (temp->next == head)
        {
            cout << "Index Out of Bound!" << endl;
            return;
        }
    }
    Node *Del = temp->next;
    if (Del == head)
    {
        cout << "Index Out of Bound!" << endl;
        return;
    }
    if (Del == tail)
    {
        tail = temp;
    }
    temp->next = Del->next;
    temp->next->prev = temp;
    delete Del;
    cout << "Node Deleted Successfully!" << endl;
}

void DoublyCircularLinkedList::UpdateNode(int val, int NewVal)
{
    if (head == nullptr)
    {
        cout << "List is Empty";
        return;
    }

    bool found = false;

    Node *temp = head;
    do
    {
        if (temp->data == val)
        {
            temp->data = NewVal;
            found = true;
        }
        temp = temp->next;
    } while (temp != head);
    if (!found)
    {
        cout << "Value " << val << " not found in the list." << endl;
    }
    else
    {
        cout << "Node(s) Updated Successfully!" << endl;
    }
}

void DoublyCircularLinkedList::UpdateNodeAtIndex(int index, int NewVal)
{
    if (head == nullptr)
    {
        cout << "List is Empty" << endl;
        return;
    }

    if (index < 0)
    {
        cout << "Invalid Index!" << endl;
        return;
    }

    Node *temp = head;
    int count = 0;
    while (count < index)
    {
        temp = temp->next;
        count++;
        if (temp == head)
        {
            cout << "Index Out of Bound!" << endl;
            return;
        }
    }
    temp->data = NewVal;
    cout << "Node Updated Successfully!" << endl;
}

void DoublyCircularLinkedList::DisplayList()
{
    if (head == nullptr)
    {
        cout << "List is Empty" << endl;
        return;
    }
    Node *temp = head;
    do
    {
        cout << temp->data << " <--> ";
        temp = temp->next;
    } while (temp != head);
    cout << "HEAD";
}

int main()
{
    DoublyCircularLinkedList list;
    int choice, val, index, newVal;
    do
    {
        cout << "\n1. Insert Node\n2. Insert Node at Index\n3. Delete Node\n4. Delete Node at Index\n5. Update Node\n6. Update Node at Index\n7. Display List\n8. Exit\nEnter Your Choice: ";
        cin >> choice;
        if (choice == 8)
            break;
        switch (choice)
        {
        case 1:
            cout << "Enter Value to Insert: ";
            cin >> val;
            list.InsertNode(val);
            break;
        case 2:
            cout << "Enter Index: ";
            cin >> index;
            cout << "Enter Value: ";
            cin >> newVal;
            list.InsertNodeAtIndex(index, newVal);
            break;
        case 3:
            cout << "Enter Value to Delete: ";
            cin >> val;
            list.DeleteNode(val);
            break;
        case 4:
            cout << "Enter Index to Delete: ";
            cin >> index;
            list.DeleteNodeAtIndex(index);
            break;
        case 5:
            cout << "Enter Value to Update: ";
            cin >> val;
            cout << "Enter New Value: ";
            cin >> newVal;
            list.UpdateNode(val, newVal);
            break;
        case 6:
            cout << "Enter Index to Update: ";
            cin >> index;
            cout << "Enter New Value: ";
            cin >> newVal;
            list.UpdateNodeAtIndex(index, newVal);
            break;
        case 7:
            list.DisplayList();
            cout << endl;
            break;
        default:
            cout << "Invalid Choice!" << endl;
        }
        system("pause");
        system("cls");
    } while (true);
    return 0;
}