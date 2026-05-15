#include <iostream>
#include <stack>
using namespace std;

class Node
{
public:
    int data;
    Node *left, *right;
    int height;

    Node(int value)
    {
        data = value;
        left = right = NULL;
        height = 1;
    }
};

class AVL
{
    Node *root;

public:
    AVL()
    {
        root = NULL;
    }

    int getHeight(Node *node)
    {
        if (node == NULL)
            return 0;

        return node->height;
    }

    int getBalance(Node *node)
    {
        if (node == NULL)
            return 0;

        return getHeight(node->left)
             - getHeight(node->right);
    }

    Node* rightRotate(Node *y)
    {
        Node *x = y->left;
        Node *T2 = x->right;

        x->right = y;
        y->left = T2;

        y->height =
            max(getHeight(y->left),
                getHeight(y->right)) + 1;

        x->height =
            max(getHeight(x->left),
                getHeight(x->right)) + 1;

        return x;
    }

    Node* leftRotate(Node *x)
    {
        Node *y = x->right;
        Node *T2 = y->left;

        y->left = x;
        x->right = T2;

        x->height =
            max(getHeight(x->left),
                getHeight(x->right)) + 1;

        y->height =
            max(getHeight(y->left),
                getHeight(y->right)) + 1;

        return y;
    }

    Node* insert(Node *node, int value)
    {
        if (node == NULL)
        {
            return new Node(value);
        }

        if (value < node->data)
        {
            node->left =
                insert(node->left, value);
        }
        else if (value > node->data)
        {
            node->right =
                insert(node->right, value);
        }
        else
        {
            return node;
        }

        node->height =
            1 + max(getHeight(node->left),
                    getHeight(node->right));

        int balance =
            getBalance(node);

        // LL Rotation
        if (balance > 1 &&
            value < node->left->data)
        {
            return rightRotate(node);
        }

        // RR Rotation
        if (balance < -1 &&
            value > node->right->data)
        {
            return leftRotate(node);
        }

        // LR Rotation
        if (balance > 1 &&
            value > node->left->data)
        {
            node->left =
                leftRotate(node->left);

            return rightRotate(node);
        }

        // RL Rotation
        if (balance < -1 &&
            value < node->right->data)
        {
            node->right =
                rightRotate(node->right);

            return leftRotate(node);
        }

        return node;
    }

    void insertNode(int value)
    {
        root = insert(root, value);
    }

    // Recursive Traversals
    void inorder(Node *root)
    {
        if (root)
        {
            inorder(root->left);
            cout << root->data << " ";
            inorder(root->right);
        }
    }

    void preorder(Node *root)
    {
        if (root)
        {
            cout << root->data << " ";
            preorder(root->left);
            preorder(root->right);
        }
    }

    void postorder(Node *root)
    {
        if (root)
        {
            postorder(root->left);
            postorder(root->right);
            cout << root->data << " ";
        }
    }

    void displayRecursive()
    {
        cout << "\nInorder: ";
        inorder(root);

        cout << "\nPreorder: ";
        preorder(root);

        cout << "\nPostorder: ";
        postorder(root);

        cout << endl;
    }

    // Non Recursive Inorder
    void inorderNR()
    {
        stack<Node*> st;
        Node *curr = root;

        cout << "Non Recursive Inorder: ";

        while (curr != NULL || !st.empty())
        {
            while (curr != NULL)
            {
                st.push(curr);
                curr = curr->left;
            }

            curr = st.top();
            st.pop();

            cout << curr->data << " ";

            curr = curr->right;
        }

        cout << endl;
    }

    // Non Recursive Preorder
    void preorderNR()
    {
        if (root == NULL)
            return;

        stack<Node*> st;
        st.push(root);

        cout << "Non Recursive Preorder: ";

        while (!st.empty())
        {
            Node *curr = st.top();
            st.pop();

            cout << curr->data << " ";

            if (curr->right)
                st.push(curr->right);

            if (curr->left)
                st.push(curr->left);
        }

        cout << endl;
    }

    // Non Recursive Postorder
    void postorderNR()
    {
        if (root == NULL)
            return;

        stack<Node*> st1, st2;
        st1.push(root);

        while (!st1.empty())
        {
            Node *temp = st1.top();
            st1.pop();

            st2.push(temp);

            if (temp->left)
                st1.push(temp->left);

            if (temp->right)
                st1.push(temp->right);
        }

        cout << "Non Recursive Postorder: ";

        while (!st2.empty())
        {
            cout << st2.top()->data << " ";
            st2.pop();
        }

        cout << endl;
    }
};

int main()
{
    AVL tree;
    int choice, value;

    do
    {
        cout << "\n===== AVL TREE =====";
        cout << "\n1. Insert";
        cout << "\n2. Recursive Traversals";
        cout << "\n3. Non Recursive Inorder";
        cout << "\n4. Non Recursive Preorder";
        cout << "\n5. Non Recursive Postorder";
        cout << "\n6. Exit";

        cout << "\nEnter choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            cout << "Enter value: ";
            cin >> value;
            tree.insertNode(value);
            break;

        case 2:
            tree.displayRecursive();
            break;

        case 3:
            tree.inorderNR();
            break;

        case 4:
            tree.preorderNR();
            break;

        case 5:
            tree.postorderNR();
            break;

        case 6:
            cout << "Exiting...\n";
            break;

        default:
            cout << "Invalid Choice!";
        }

    } while (choice != 6);

    return 0;
}