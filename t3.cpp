#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* left;
    Node* right;

    Node(int value) {
        data = value;
        left = right = nullptr;
    }
};

Node* insert(Node* root, int value) {
    if (root == nullptr)
        return new Node(value);

    if (value < root->data)
        root->left = insert(root->left, value);
    else if (value > root->data)
        root->right = insert(root->right, value);

    return root;
}

Node* deleteLeaf(Node* root, int id) {
    if (root == nullptr)
        return nullptr;

    if (id < root->data)
        root->left = deleteLeaf(root->left, id);
    else if (id > root->data)
        root->right = deleteLeaf(root->right, id);
    else {
        if (root->left == nullptr && root->right == nullptr) {
            delete root;
            return nullptr;
        }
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

int main() {
    Node* root = nullptr;
    int values[] = {50, 30, 70, 20, 40, 60, 80};

    for (int i = 0; i < 7; i++)
        root = insert(root, values[i]);

    cout << "BST before deletion: ";
    inorder(root);

    int id;
    cout << "\nEnter leaf product ID to delete: ";
    cin >> id;

    root = deleteLeaf(root, id);

    cout << "BST after deletion: ";
    inorder(root);

    return 0;
}