#include <iostream>

using namespace std;

class Node
{
public:
    int data;
    Node* left;
    Node* right;

    Node(int val)
    {
        data = val;
        left = nullptr;
        right = nullptr;
    }
};

class BST
{
    Node* root;

    Node* InsertUtil(Node* node, int val)
    {
        if (node == nullptr)
        {
            return new Node(val);
        }
        if (val < node->data)
        {
            node->left = InsertUtil(node->left, val);
        }
        else if (val > node->data)
        {
            node->right = InsertUtil(node->right, val);
        }
        return node;
    }

    bool SearchUtil(Node* node, int val)
    {
        if (node == nullptr)
        {
            return false;
        }
        if (node->data == val)
        {
            return true;
        }
        if (val < node->data)
        {
            return SearchUtil(node->left, val);
        }
        return SearchUtil(node->right, val);
    }

    Node* MinValueNode(Node* node)
    {
        Node* current = node;
        while (current && current->left != nullptr)
        {
            current = current->left;
        }
        return current;
    }

    Node* DeleteUtil(Node* node, int val)
    {
        if (node == nullptr)
        {
            return node;
        }
        if (val < node->data)
        {
            node->left = DeleteUtil(node->left, val);
        }
        else if (val > node->data)
        {
            node->right = DeleteUtil(node->right, val);
        }
        else
        {
            if (node->left == nullptr)
            {
                Node* temp = node->right;
                delete node;
                return temp;
            }
            else if (node->right == nullptr)
            {
                Node* temp = node->left;
                delete node;
                return temp;
            }

            Node* temp = MinValueNode(node->right);
            node->data = temp->data;
            node->right = DeleteUtil(node->right, temp->data);
        }
        return node;
    }

    void InorderUtil(Node* node)
    {
        if (node == nullptr)
            return;
        InorderUtil(node->left);
        cout << node->data << " ";
        InorderUtil(node->right);
    }

    void PreorderUtil(Node* node)
    {
        if (node == nullptr)
            return;
        cout << node->data << " ";
        PreorderUtil(node->left);
        PreorderUtil(node->right);
    }

    void PostorderUtil(Node* node)
    {
        if (node == nullptr)
            return;
        PostorderUtil(node->left);
        PostorderUtil(node->right);
        cout << node->data << " ";
    }

    void DestroyTree(Node* node)
    {
        if (node == nullptr)
            return;
        DestroyTree(node->left);
        DestroyTree(node->right);
        delete node;
    }

public:
    BST()
    {
        root = nullptr;
    }

    ~BST()
    {
        DestroyTree(root);
    }

    void Insert(int val)
    {
        root = InsertUtil(root, val);
    }

    bool Search(int val)
    {
        return SearchUtil(root, val);
    }

    void Delete(int val)
    {
        root = DeleteUtil(root, val);
    }

    void Inorder()
    {
        InorderUtil(root);
        cout << endl;
    }

    void Preorder()
    {
        PreorderUtil(root);
        cout << endl;
    }

    void Postorder()
    {
        PostorderUtil(root);
        cout << endl;
    }
};

int main()
{
    BST tree;
    int choice, val;
    do
    {
        cout << "\n1. Insert\n2. Search\n3. Delete\n4. Inorder Traversal\n5. Preorder Traversal\n6. Postorder Traversal\n7. Exit\nEnter Your Choice: ";
        cin >> choice;
        if (choice == 7)
            break;
        switch (choice)
        {
        case 1:
            cout << "Enter Value to Insert: ";
            cin >> val;
            tree.Insert(val);
            break;
        case 2:
            cout << "Enter Value to Search: ";
            cin >> val;
            cout << "Search result: " << (tree.Search(val) ? "Found" : "Not Found") << endl;
            break;
        case 3:
            cout << "Enter Value to Delete: ";
            cin >> val;
            tree.Delete(val);
            break;
        case 4:
            cout << "Inorder Traversal: ";
            tree.Inorder();
            break;
        case 5:
            cout << "Preorder Traversal: ";
            tree.Preorder();
            break;
        case 6:
            cout << "Postorder Traversal: ";
            tree.Postorder();
            break;
        default:
            cout << "Invalid Choice!" << endl;
        }
        system("pause");
        system("cls");
    } while (true);
    return 0;
}
