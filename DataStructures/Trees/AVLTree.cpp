#include <iostream>

using namespace std;

int Max(int first, int second)
{
    return (first > second) ? first : second;
}

class Node
{
public:
    int data;
    Node* left;
    Node* right;
    int height;

    Node(int val)
    {
        data = val;
        left = nullptr;
        right = nullptr;
        height = 1;
    }
};

class AVLTree
{
    Node* root;

    int GetHeight(Node* node)
    {
        if (node == nullptr)
            return 0;
        return node->height;
    }

    int GetBalance(Node* node)
    {
        if (node == nullptr)
            return 0;
        return GetHeight(node->left) - GetHeight(node->right);
    }

    Node* RightRotate(Node* y)
    {
        Node* x = y->left;
        Node* T2 = x->right;

        x->right = y;
        y->left = T2;

        y->height = Max(GetHeight(y->left), GetHeight(y->right)) + 1;
        x->height = Max(GetHeight(x->left), GetHeight(x->right)) + 1;

        return x;
    }

    Node* LeftRotate(Node* x)
    {
        Node* y = x->right;
        Node* T2 = y->left;

        y->left = x;
        x->right = T2;

        x->height = Max(GetHeight(x->left), GetHeight(x->right)) + 1;
        y->height = Max(GetHeight(y->left), GetHeight(y->right)) + 1;

        return y;
    }

    Node* InsertUtil(Node* node, int val)
    {
        if (node == nullptr)
            return new Node(val);

        if (val < node->data)
        {
            node->left = InsertUtil(node->left, val);
        }
        else if (val > node->data)
        {
            node->right = InsertUtil(node->right, val);
        }
        else
        {
            return node;
        }

        node->height = 1 + Max(GetHeight(node->left), GetHeight(node->right));

        int balance = GetBalance(node);

        if (balance > 1 && val < node->left->data)
        {
            return RightRotate(node);
        }

        if (balance < -1 && val > node->right->data)
        {
            return LeftRotate(node);
        }

        if (balance > 1 && val > node->left->data)
        {
            node->left = LeftRotate(node->left);
            return RightRotate(node);
        }

        if (balance < -1 && val < node->right->data)
        {
            node->right = RightRotate(node->right);
            return LeftRotate(node);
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
    AVLTree()
    {
        root = nullptr;
    }

    ~AVLTree()
    {
        DestroyTree(root);
    }

    void Insert(int val)
    {
        root = InsertUtil(root, val);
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
    AVLTree tree;
    int choice, val;
    do
    {
        cout << "\n1. Insert\n2. Inorder Traversal\n3. Preorder Traversal\n4. Postorder Traversal\n5. Exit\nEnter Your Choice: ";
        cin >> choice;
        if (choice == 5)
            break;
        switch (choice)
        {
        case 1:
            cout << "Enter Value to Insert: ";
            cin >> val;
            tree.Insert(val);
            break;
        case 2:
            cout << "Inorder Traversal: ";
            tree.Inorder();
            break;
        case 3:
            cout << "Preorder Traversal: ";
            tree.Preorder();
            break;
        case 4:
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
