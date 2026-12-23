#include <iostream>
using namespace std;

class Node
{
public:
    int data;
    Node* left;
    Node* right;

    Node(int value)
    {
        data = value;
        left = right = NULL;
    }
};

class BinaryTree
{
public:
    Node* root;

    BinaryTree()
    {
        root = NULL;
    }

    // CREATE: Insert root
    void createRoot(int value)
    {
        root = new Node(value);
    }

    // Insert left child
    void insertLeft(Node* parent, int value)
    {
        if (parent == NULL)
            return;

        if (parent->left == NULL)
            parent->left = new Node(value);
        else
            cout << "Left child already exists!\n";
    }

    // Insert right child
    void insertRight(Node* parent, int value)
    {
        if (parent == NULL)
            return;

        if (parent->right == NULL)
            parent->right = new Node(value);
        else
            cout << "Right child already exists!\n";
    }

    // SEARCH
    Node* search(Node* node, int value)
    {
        if (node == NULL)
            return NULL;

        if (node->data == value)
            return node;

        Node* found = search(node->left, value);

        if (found != NULL)
            return found;

        return search(node->right, value);
    }

    // UPDATE
    bool update(int oldValue, int newValue)
    {
        Node* found = search(root, oldValue);

        if (found == NULL)
            return false;

        found->data = newValue;
        return true;
    }

    // INORDER: Left, Root, Right
    void inorder(Node* node)
    {
        if (node == NULL)
            return;

        inorder(node->left);
        cout << node->data << " ";
        inorder(node->right);
    }

    // PREORDER: Root, Left, Right
    void preorder(Node* node)
    {
        if (node == NULL)
            return;

        cout << node->data << " ";
        preorder(node->left);
        preorder(node->right);
    }

    // POSTORDER: Left, Right, Root
    void postorder(Node* node)
    {
        if (node == NULL)
            return;

        postorder(node->left);
        postorder(node->right);
        cout << node->data << " ";
    }
};

int main()
{
    BinaryTree tree;

    tree.createRoot(10);

    tree.insertLeft(tree.root, 20);
    tree.insertRight(tree.root, 30);

    tree.insertLeft(tree.root->left, 40);
    tree.insertRight(tree.root->left, 50);

    cout << "Inorder: ";
    tree.inorder(tree.root);

    cout << "\nPreorder: ";
    tree.preorder(tree.root);

    cout << "\nPostorder: ";
    tree.postorder(tree.root);

    int value = 50;

    if (tree.search(tree.root, value))
        cout << "\nValue found!";
    else
        cout << "\nValue not found!";

    tree.update(50, 60);


    cout << endl;

    return 0;
}

