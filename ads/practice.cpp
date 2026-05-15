#include <iostream>
#include <stack>
#include <queue>

using namespace std;

class Node
{
public:
    int data;
    Node *left;
    Node *right;

    Node(int data)
    {
        this->data = data;
        this->left = NULL;
        this->right = NULL;
    };
};

Node *insertIntoBST(Node *&root, int data)
{
    if (root == NULL)
    {
        root = new Node(data);
        return root;
    };
    if (data > root->data)
    {
        root->right = insertIntoBST(root->right, data);
    };
    if (data < root->data)
    {
        root->left = insertIntoBST(root->left, data);
    };
    return root;
};

void takeInput(Node *&root)
{
    int data;
    cin >> data;
    while (data != -1)
    {
        root = insertIntoBST(root, data);
        cin >> data;
    };
};

void levelOrder(Node *&root)
{
    queue<Node *> q;
    q.push(root);
    q.push(NULL);
    while (!q.empty())
    {
        Node *temp = q.front();
        if (temp != NULL)
        {
            cout << temp->data << " ";
        }
        q.pop();
        if (temp == NULL)
        {
            cout << endl;
            if (!q.empty())
            {
                q.push(NULL);
            };
        }
        else
        {
            if (temp->left)
            {
                q.push(temp->left);
            };
            if (temp->right)
            {
                q.push(temp->right);
            };
        }
    };
}

void inorder(Node *&root)
{
    if (root != NULL)
    {
        inorder(root->left);
        cout << root->data << " ";
        inorder(root->right);
    }
}

void preorder(Node *&root)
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

bool search(Node *&root, int key)
{
    while (root != NULL)
    {
        if (key == root->data)
        {
            return true;
        }
        else if (key > root->data)
        {
            return search(root->right, key);
        }
        else if (key < root->data)
        {
            return search(root->left, key);
        }
    }
    return false;
}

int min(Node *&root)
{
    if (root->left == NULL)
    {
        return root->data;
    }
    return min(root->left);
}

int max(Node *&root)
{
    if (root->right == NULL)
    {
        return root->data;
    }
    return max(root->right);
}

int del(Node *&root, int de)
{
    if (root == NULL)
    {
        return root->data;
    }
    if (de == root->data)
    {
        if (root->left == NULL && root->right == NULL)
        {
            delete root;
            return 0;
        }
        else if (root->left == NULL && root->right != NULL)
        {
            int temp = root->right->data;
            root->data = temp;
            delete root->right;
            return temp;
        }
        else if (root->left != NULL && root->right == NULL)
        {
            int temp = root->left->data;
            root->data = temp;
            delete root->left;
            return temp;
        }
        else
        {
            int temp = min(root->right);
            root->data = temp;
            delete root->right;
            return root->data;
        }
    }
}

int main()
{
    Node *root = NULL;
    int key;
    int de;
    cout << "enter data" << endl;
    takeInput(root);
    cout << "print levelOrder: " << endl;
    levelOrder(root);
    cout << endl;
    cout << "print inorder: " << endl;
    inorder(root);
    cout << endl;
    cout << "print preorder: " << endl;
    preorder(root);
    cout << endl;
    cout << "postorder: " << endl;
    postorder(root);
    cout << endl;
    cout << "enter key to search: ";
    cin >> key;
    bool ans = search(root, key);
    cout << ans << endl;
    cout << "the minimum value is: " << endl;
    int minimum = min(root);
    cout << minimum << endl;
    cout << "the maximum value is: " << endl;
    int maximum = max(root);
    cout << maximum << endl;
    cout << "key to delete: " << endl;
    cin >> de;
    del(root, de);
}