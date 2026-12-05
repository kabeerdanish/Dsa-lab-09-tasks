#include <iostream>
using namespace std;

int rotations = 0;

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
    rotations++;

    Node* x = y->left;
    Node* temp = x->right;

    x->right = y;
    y->left = temp;

    updateHeight(y);
    updateHeight(x);

    return x;
}

Node* leftRotate(Node* x) {
    rotations++;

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

    if (bf > 1 && getBF(root->left) >= 0)
        return rightRotate(root);

    if (bf < -1 && getBF(root->right) <= 0)
        return leftRotate(root);

    if (bf > 1 && getBF(root->left) < 0) {
        root->left = leftRotate(root->left);
        return rightRotate(root);
    }

    if (bf < -1 && getBF(root->right) > 0) {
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

void displayBF(Node* root) {
    if (root == nullptr)
        return;

    displayBF(root->left);

    cout << root->data << "(" << getBF(root) << ") ";

    displayBF(root->right);
}

void display(Node* root) {
    cout << "\nRoot: ";

    if (root != nullptr)
        cout << root->data;
    else
        cout << "Empty";

    cout << "\nHeight: " << getHeight(root);

    cout << "\nBalance Factors: ";
    displayBF(root);

    cout << "\nTotal Rotations: " << rotations << endl;

    cout << "--------------------------\n";
}

int main() {
    Node* root = nullptr;

    int initial[] = {
        50, 30, 70, 20, 40, 60, 80, 10, 25, 35, 45
    };

    cout << "INITIAL INSERTIONS\n";

    for (int i = 0; i < 11; i++) {
        cout << "\nInserting: " << initial[i] << endl;

        root = insert(root, initial[i]);

        display(root);
    }

    int insertValues[] = {5, 15, 22, 27};

    cout << "\nADDITIONAL INSERTIONS\n";

    for (int i = 0; i < 4; i++) {
        cout << "\nInserting: " << insertValues[i] << endl;

        root = insert(root, insertValues[i]);

        display(root);
    }

    cout << "\nDELETING 80\n";
    root = deleteNode(root, 80);
    display(root);

    int moreValues[] = {90, 100};

    cout << "\nMORE INSERTIONS\n";

    for (int i = 0; i < 2; i++) {
        cout << "\nInserting: " << moreValues[i] << endl;

        root = insert(root, moreValues[i]);

        display(root);
    }

    int deleteValues[] = {70, 60};

    cout << "\nFINAL DELETIONS\n";

    for (int i = 0; i < 2; i++) {
        cout << "\nDeleting: " << deleteValues[i] << endl;

        root = deleteNode(root, deleteValues[i]);

        display(root);
    }

    return 0;
}