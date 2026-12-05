#include <iostream>
#include <queue>
using namespace std;

struct Node {
    int data;
    Node* left;
    Node* right;
    int height;

    Node(int value) {
        data = value;
        left = right = nullptr;
        height = 1;
    }
};

int getHeight(Node* root) {
    if (root == nullptr)
        return 0;

    return root->height;
}

int getBF(Node* root) {
    if (root == nullptr)
        return 0;

    return getHeight(root->left) - getHeight(root->right);
}

void updateHeight(Node* root) {
    root->height = 1 + max(getHeight(root->left),
                           getHeight(root->right));
}

Node* rightRotate(Node* y) {
    Node* x = y->left;
    Node* temp = x->right;

    x->right = y;
    y->left = temp;

    updateHeight(y);
    updateHeight(x);

    return x;
}

Node* leftRotate(Node* x) {
    Node* y = x->right;
    Node* temp = y->left;

    y->left = x;
    x->right = temp;

    updateHeight(x);
    updateHeight(y);

    return y;
}

Node* balance(Node* root) {
    if (root == nullptr)
        return root;

    updateHeight(root);

    int bf = getBF(root);

    // LL Case
    if (bf > 1 && getBF(root->left) >= 0) {
        cout << "LL Rotation at " << root->data << endl;
        return rightRotate(root);
    }

    // RR Case
    if (bf < -1 && getBF(root->right) <= 0) {
        cout << "RR Rotation at " << root->data << endl;
        return leftRotate(root);
    }

    // LR Case
    if (bf > 1 && getBF(root->left) < 0) {
        cout << "LR Rotation at " << root->data << endl;
        root->left = leftRotate(root->left);
        return rightRotate(root);
    }

    // RL Case
    if (bf < -1 && getBF(root->right) > 0) {
        cout << "RL Rotation at " << root->data << endl;
        root->right = rightRotate(root->right);
        return leftRotate(root);
    }

    return root;
}

Node* insert(Node* root, int value) {
    if (root == nullptr)
        return new Node(value);

    if (value < root->data)
        root->left = insert(root->left, value);

    else if (value > root->data)
        root->right = insert(root->right, value);

    return balance(root);
}

Node* findMin(Node* root) {
    while (root->left != nullptr)
        root = root->left;

    return root;
}

Node* deleteNode(Node* root, int value) {
    if (root == nullptr)
        return nullptr;

    if (value < root->data)
        root->left = deleteNode(root->left, value);

    else if (value > root->data)
        root->right = deleteNode(root->right, value);

    else {
        if (root->left == nullptr) {
            Node* temp = root->right;
            delete root;
            return temp;
        }

        else if (root->right == nullptr) {
            Node* temp = root->left;
            delete root;
            return temp;
        }

        Node* temp = findMin(root->right);

        root->data = temp->data;

        root->right = deleteNode(root->right, temp->data);
    }

    return balance(root);
}

void inorder(Node* root) {
    if (root == nullptr)
        return;

    inorder(root->left);
    cout << root->data << "(" << getBF(root) << ") ";
    inorder(root->right);
}

void levelOrder(Node* root) {
    if (root == nullptr)
        return;

    queue<Node*> q;
    q.push(root);

    while (!q.empty()) {
        Node* temp = q.front();
        q.pop();

        cout << temp->data << " ";

        if (temp->left != nullptr)
            q.push(temp->left);

        if (temp->right != nullptr)
            q.push(temp->right);
    }
}

int main() {
    Node* root = nullptr;

    int values[] = {45, 25, 65, 15, 35, 55,
                    75, 10, 20, 30, 40, 5};

    cout << "INSERTION PROCESS\n";

    for (int i = 0; i < 12; i++) {
        cout << "\nInserting: " << values[i] << endl;

        root = insert(root, values[i]);

        cout << "Inorder with Balance Factors: ";
        inorder(root);
        cout << endl;
    }

    int deletions[] = {75, 65, 55};

    cout << "\nDELETION PROCESS\n";

    for (int i = 0; i < 3; i++) {
        cout << "\nDeleting: " << deletions[i] << endl;

        root = deleteNode(root, deletions[i]);

        cout << "Inorder with Balance Factors: ";
        inorder(root);
        cout << endl;
    }

    cout << "\nFINAL AVL TREE\n";

    cout << "Inorder Traversal: ";
    inorder(root);

    cout << "\nLevel Order Traversal: ";
    levelOrder(root);

    return 0;
}