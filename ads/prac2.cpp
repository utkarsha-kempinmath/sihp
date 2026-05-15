#include <iostream>
#include <stack>
using namespace std;

class Node
{
public:
    int data;
    Node *left, *right;
    bool lThread, rThread;

    Node(int value)
    {
        data = value;
        left = right = NULL;
        lThread = rThread = true;
    }
};

class ThreadedBinaryTree
{
    Node *root;

public:
    ThreadedBinaryTree()
    {
        root = NULL;
    }

    void insert(int value)
    {
        Node *ptr = root;
        Node *parent = NULL;

        while (ptr != NULL)
        {
            if (value == ptr->data)
            {
                cout << "Duplicate value not allowed!\n";
                return;
            }

            parent = ptr;

            if (value < ptr->data)
            {
                if (!ptr->lThread)
                    ptr = ptr->left;
                else
                    break;
            }
            else
            {
                if (!ptr->rThread)
                    ptr = ptr->right;
                else
                    break;
            }
        }

        Node *newNode = new Node(value);

        if (parent == NULL)
        {
            root = newNode;
            return;
        }

        if (value < parent->data)
        {
            newNode->left = parent->left;
            newNode->right = parent;

            parent->lThread = false;
            parent->left = newNode;
        }
        else
        {
            newNode->left = parent;
            newNode->right = parent->right;

            parent->rThread = false;
            parent->right = newNode;
        }
    }

    // Recursive Inorder
    void inorderRecursive(Node *temp)
    {
        if (temp == NULL)
            return;

        if (!temp->lThread)
            inorderRecursive(temp->left);

        cout << temp->data << " ";

        if (!temp->rThread)
            inorderRecursive(temp->right);
    }

    void inorderRec()
    {
        cout << "Recursive Inorder: ";
        inorderRecursive(root);
        cout << endl;
    }

    // Recursive Preorder
    void preorderRecursive(Node *temp)
    {
        if (temp == NULL)
            return;

        cout << temp->data << " ";

        if (!temp->lThread)
            preorderRecursive(temp->left);

        if (!temp->rThread)
            preorderRecursive(temp->right);
    }

    void preorderRec()
    {
        cout << "Recursive Preorder: ";
        preorderRecursive(root);
        cout << endl;
    }

    // Non Recursive Inorder
    void inorderNonRecursive()
    {
        if (root == NULL)
            return;

        Node *current = root;

        while (!current->lThread)
        {
            current = current->left;
        }

        cout << "Non Recursive Inorder: ";

        while (current != NULL)
        {
            cout << current->data << " ";

            if (current->rThread)
            {
                current = current->right;
            }
            else
            {
                current = current->right;

                while (current != NULL &&
                       !current->lThread)
                {
                    current = current->left;
                }
            }
        }

        cout << endl;
    }

    // Non Recursive Preorder
    void preorderNonRecursive()
    {
        if (root == NULL)
            return;

        Node *current = root;

        cout << "Non Recursive Preorder: ";

        while (current != NULL)
        {
            cout << current->data << " ";

            if (!current->lThread)
            {
                current = current->left;
            }
            else if (!current->rThread)
            {
                current = current->right;
            }
            else
            {
                while (current != NULL &&
                       current->rThread)
                {
                    current = current->right;
                }

                if (current != NULL)
                    current = current->right;
            }
        }

        cout << endl;
    }
};

int main()
{
    ThreadedBinaryTree tree;
    int choice, value;

    do
    {
        cout << "\n===== THREADED BINARY TREE =====";
        cout << "\n1. Insert";
        cout << "\n2. Recursive Inorder";
        cout << "\n3. Recursive Preorder";
        cout << "\n4. Non Recursive Inorder";
        cout << "\n5. Non Recursive Preorder";
        cout << "\n6. Exit";

        cout << "\nEnter choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            cout << "Enter value: ";
            cin >> value;
            tree.insert(value);
            break;

        case 2:
            tree.inorderRec();
            break;

        case 3:
            tree.preorderRec();
            break;

        case 4:
            tree.inorderNonRecursive();
            break;

        case 5:
            tree.preorderNonRecursive();
            break;

        case 6:
            cout << "Exiting...\n";
            break;

        default:
            cout << "Invalid Choice!\n";
        }

    } while (choice != 6);

    return 0;
}