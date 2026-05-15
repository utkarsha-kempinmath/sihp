#include <iostream>
#include <stack>
#include <queue>
using namespace std;

class Node
{
public:
    int data;
    Node *left, *right;

    Node(int value)
    {
        data = value;
        left = right = NULL;
    }
};

class BST
{
private:
    Node *root;

public:
    BST()
    {
        root = NULL;
    }

    // Insert Node
    Node* insert(Node *root, int value)
    {
        if (root == NULL)
        {
            return new Node(value);
        }

        if (value < root->data)
        {
            root->left = insert(root->left, value);
        }
        else if (value > root->data)
        {
            root->right = insert(root->right, value);
        }

        return root;
    }

    void insertNode(int value)
    {
        root = insert(root, value);
    }

    // Find Minimum Value Node
    Node* minValueNode(Node *node)
    {
        Node *current = node;

        while (current && current->left != NULL)
        {
            current = current->left;
        }

        return current;
    }

    // Delete Node
    Node* deleteNode(Node *root, int key)
    {
        if (root == NULL)
            return root;

        if (key < root->data)
        {
            root->left = deleteNode(root->left, key);
        }
        else if (key > root->data)
        {
            root->right = deleteNode(root->right, key);
        }
        else
        {
            // Node with one or no child
            if (root->left == NULL)
            {
                Node *temp = root->right;
                delete root;
                return temp;
            }
            else if (root->right == NULL)
            {
                Node *temp = root->left;
                delete root;
                return temp;
            }

            // Node with two children
            Node *temp = minValueNode(root->right);
            root->data = temp->data;
            root->right = deleteNode(root->right, temp->data);
        }

        return root;
    }

    void deleteValue(int key)
    {
        root = deleteNode(root, key);
    }

    // Recursive Traversals
    void inorder(Node *root)
    {
        if (root != NULL)
        {
            inorder(root->left);
            cout << root->data << " ";
            inorder(root->right);
        }
    }

    void preorder(Node *root)
    {
        if (root != NULL)
        {
            cout << root->data << " ";
            preorder(root->left);
            preorder(root->right);
        }
    }

    void postorder(Node *root)
    {
        if (root != NULL)
        {
            postorder(root->left);
            postorder(root->right);
            cout << root->data << " ";
        }
    }

    // Non-Recursive Inorder
    void inorderNonRecursive()
    {
        stack<Node*> st;
        Node *current = root;




    

        
        while (current != NULL || !st.empty())
        {
            while (current != NULL)
            {
                st.push(current);
                current = current->left;
            }

            current = st.top();
            st.pop();

            cout << current->data << " ";
            current = current->right;
        }
    }

    // Non-Recursive Preorder
    void preorderNonRecursive()
    {
        if (root == NULL)
            return;

        stack<Node*> st;
        st.push(root);

        while (!st.empty())
        {
            Node *current = st.top();
            st.pop();

            cout << current->data << " ";

            if (current->right)
                st.push(current->right);

            if (current->left)
                st.push(current->left);
        }
    }

    // Non-Recursive Postorder
    void postorderNonRecursive()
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

        while (!st2.empty())
        {
            cout << st2.top()->data << " ";
            st2.pop();
        }
    }

    // Level Wise Printing
    void levelOrder()
    {
        if (root == NULL)
        {
            cout << "Tree is empty!" << endl;
            return;
        }

        queue<Node*> q;
        q.push(root);

        while (!q.empty())
        {
            int size = q.size();

            while (size--)
            {
                Node *current = q.front();
                q.pop();

                cout << current->data << " ";

                if (current->left)
                    q.push(current->left);

                if (current->right)
                    q.push(current->right);
            }

            cout << endl;
        }
    }

    void displayRecursiveTraversals()
    {
        cout << "\nInorder Traversal: ";
        inorder(root);

        cout << "\nPreorder Traversal: ";
        preorder(root);

        cout << "\nPostorder Traversal: ";
        postorder(root);

        cout << endl;
    }
};

int main()
{
    BST tree;
    int choice, value;

    do
    {
        cout << "\n===== BINARY SEARCH TREE MENU =====";
        cout << "\n1. Insert Node";
        cout << "\n2. Delete Node";
        cout << "\n3. Recursive Traversals";
        cout << "\n4. Non-Recursive Inorder";
        cout << "\n5. Non-Recursive Preorder";
        cout << "\n6. Non-Recursive Postorder";
        cout << "\n7. Level Wise Printing";
        cout << "\n8. Exit";

        cout << "\nEnter choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            cout << "Enter value to insert: ";
            cin >> value;
            tree.insertNode(value);
            cout << "Node inserted successfully!" << endl;
            break;

        case 2:
            cout << "Enter value to delete: ";
            cin >> value;
            tree.deleteValue(value);
            cout << "Node deleted successfully!" << endl;
            break;

        case 3:
            tree.displayRecursiveTraversals();
            break;

        case 4:
            cout << "Non-Recursive Inorder: ";
            tree.inorderNonRecursive();
            cout << endl;
            break;

        case 5:
            cout << "Non-Recursive Preorder: ";
            tree.preorderNonRecursive();
            cout << endl;
            break;

        case 6:
            cout << "Non-Recursive Postorder: ";
            tree.postorderNonRecursive();
            cout << endl;
            break;

        case 7:
            cout << "Level Wise Printing:\n";
            tree.levelOrder();
            break;

        case 8:
            cout << "Exiting program..." << endl;
            break;

        default:
            cout << "Invalid choice!" << endl;
        }

    } while (choice != 8);

    return 0;
}