#include <iostream>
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
    int lh = getHeight(root->left);
    int rh = getHeight(root->right);

    root->height = 1 + (lh > rh ? lh : rh);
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

// Normal BST insertion
Node* insert(Node* root, int value) {
    if (root == nullptr)
        return new Node(value);

    if (value < root->data)
        root->left = insert(root->left, value);

    else if (value > root->data)
        root->right = insert(root->right, value);

    updateHeight(root);

    return root;
}

// Convert existing BST into AVL using rotations
Node* convertToAVL(Node* root) {
    if (root == nullptr)
        return nullptr;

    root->left = convertToAVL(root->left);
    root->right = convertToAVL(root->right);

    updateHeight(root);

    int bf = getBF(root);

    if (bf > 1) {
        if (getBF(root->left) < 0)
            root->left = leftRotate(root->left);

        return rightRotate(root);
    }

    if (bf < -1) {
        if (getBF(root->right) > 0)
            root->right = rightRotate(root->right);

        return leftRotate(root);
    }

    return root;
}

void inorder(Node* root) {
    if (root == nullptr)
        return;

    inorder(root->left);
    cout << root->data << " ";
    inorder(root->right);
}

void displayBF(Node* root) {
    if (root == nullptr)
        return;

    displayBF(root->left);

    cout << root->data << "(" << getBF(root) << ") ";

    displayBF(root->right);
}

void levelOrder(Node* root) {
    if (root == nullptr)
        return;

    Node* q[100];
    int front = 0, rear = 0;

    q[rear++] = root;

    while (front < rear) {
        Node* temp = q[front++];

        cout << temp->data << " ";

        if (temp->left != nullptr)
            q[rear++] = temp->left;

        if (temp->right != nullptr)
            q[rear++] = temp->right;
    }
}

int main() {
    Node* root = nullptr;

    int values[] = {
        100, 90, 80, 70, 60,
        50, 40, 30, 20, 10
    };

    cout << "CONSTRUCTING NORMAL BST\n";

    for (int i = 0; i < 10; i++)
        root = insert(root, values[i]);

    cout << "\nOriginal BST Height: "
         << getHeight(root) << endl;

    cout << "Original BST Inorder: ";
    inorder(root);

    cout << "\n\nCONVERTING BST INTO AVL\n";

    root = convertToAVL(root);

    cout << "\nFINAL AVL TREE\n";

    cout << "Root: " << root->data << endl;

    cout << "Height: " << getHeight(root) << endl;

    cout << "Inorder Traversal: ";
    inorder(root);

    cout << "\nLevel Order Traversal: ";
    levelOrder(root);

    cout << "\nBalance Factors: ";
    displayBF(root);

    cout << endl;

    return 0;
}