#include <iostream>

using namespace std;

class TreeNode
{
public:
    int data;
    TreeNode** children;
    int childrenCount;
    int capacity;

    TreeNode(int val)
    {
        data = val;
        capacity = 2;
        childrenCount = 0;
        children = new TreeNode*[capacity];
    }

    ~TreeNode()
    {
        delete[] children;
    }

    void AddChild(TreeNode* child)
    {
        if (childrenCount == capacity)
        {
            capacity *= 2;
            TreeNode** newChildren = new TreeNode*[capacity];
            for (int i = 0; i < childrenCount; i++)
            {
                newChildren[i] = children[i];
            }
            delete[] children;
            children = newChildren;
        }
        children[childrenCount++] = child;
    }
};

class GeneralTree
{
    TreeNode* root;

    void PreorderUtil(TreeNode* node)
    {
        if (node == nullptr)
            return;
        cout << node->data << " ";
        for (int i = 0; i < node->childrenCount; i++)
        {
            PreorderUtil(node->children[i]);
        }
    }

    void PostorderUtil(TreeNode* node)
    {
        if (node == nullptr)
            return;
        for (int i = 0; i < node->childrenCount; i++)
        {
            PostorderUtil(node->children[i]);
        }
        cout << node->data << " ";
    }

    TreeNode* FindNode(TreeNode* node, int val)
    {
        if (node == nullptr)
            return nullptr;
        if (node->data == val)
            return node;
        for (int i = 0; i < node->childrenCount; i++)
        {
            TreeNode* found = FindNode(node->children[i], val);
            if (found != nullptr)
                return found;
        }
        return nullptr;
    }

    void DestroyTree(TreeNode* node)
    {
        if (node == nullptr)
            return;
        for (int i = 0; i < node->childrenCount; i++)
        {
            DestroyTree(node->children[i]);
        }
        delete node;
    }

public:
    GeneralTree(TreeNode* r = nullptr)
    {
        root = r;
    }

    ~GeneralTree()
    {
        DestroyTree(root);
    }

    TreeNode* Find(int val)
    {
        return FindNode(root, val);
    }

    void Preorder()
    {
        cout << "Preorder Traversal: ";
        PreorderUtil(root);
        cout << endl;
    }

    void Postorder()
    {
        cout << "Postorder Traversal: ";
        PostorderUtil(root);
        cout << endl;
    }
};

int main()
{
    int rootVal;
    cout << "Enter Root Node Value: ";
    cin >> rootVal;
    TreeNode* rootNode = new TreeNode(rootVal);
    GeneralTree tree(rootNode);

    int choice, parentVal, childVal;
    do
    {
        cout << "\n1. Add Child Node\n2. Preorder Traversal\n3. Postorder Traversal\n4. Exit\nEnter Your Choice: ";
        cin >> choice;
        if (choice == 4)
            break;
        switch (choice)
        {
        case 1:
            cout << "Enter Parent Node Value: ";
            cin >> parentVal;
            cout << "Enter Child Node Value: ";
            cin >> childVal;
            {
                TreeNode* parentNode = tree.Find(parentVal);
                if (parentNode != nullptr)
                {
                    parentNode->AddChild(new TreeNode(childVal));
                    cout << "Child Node Added Successfully!" << endl;
                }
                else
                {
                    cout << "Parent Node not found!" << endl;
                }
            }
            break;
        case 2:
            tree.Preorder();
            break;
        case 3:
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
