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

Node* search(Node* root, int key) {
    if (root == nullptr || root->data == key)
        return root;

    if (key < root->data)
        return search(root->left, key);

    return search(root->right, key);
}

Node* findMin(Node* root) {
    while (root->left != nullptr)
        root = root->left;

    return root;
}

Node* deleteNode(Node* root, int key) {
    if (root == nullptr)
        return nullptr;

    if (key < root->data)
        root->left = deleteNode(root->left, key);

    else if (key > root->data)
        root->right = deleteNode(root->right, key);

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

// Collect leaves in ascending order without modifying the tree
void collectLeaves(Node* root, int arr[], int& count) {
    if (root == nullptr)
        return;

    collectLeaves(root->left, arr, count);

    if (root->left == nullptr && root->right == nullptr)
        arr[count++] = root->data;

    collectLeaves(root->right, arr, count);
}

void inorder(Node* root) {
    if (root == nullptr)
        return;

    inorder(root->left);
    cout << root->data << " ";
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

        cout << temp->data << "(" << getBF(temp) << ") ";

        if (temp->left != nullptr)
            q.push(temp->left);

        if (temp->right != nullptr)
            q.push(temp->right);
    }
}

int main() {
    Node* root = nullptr;

    int initial[] = {40, 20, 60, 10, 30, 50, 70, 25, 35};

    cout << "INITIAL INSERTION\n";

    for (int i = 0; i < 9; i++)
        root = insert(root, initial[i]);

    cout << "Initial Root: " << root->data << endl;

    // Search operations
    int keys[] = {25, 55, 70};

    cout << "\nSEARCH OPERATIONS\n";

    for (int i = 0; i < 3; i++) {
        if (search(root, keys[i]) != nullptr)
            cout << keys[i] << " Found\n";
        else
            cout << keys[i] << " Not Found\n";
    }

    // Delete root
    cout << "\nDELETING ROOT: " << root->data << endl;

    root = deleteNode(root, root->data);

    cout << "New Root: " << root->data << endl;

    // Additional insertions
    int values[] = {15, 5, 65, 75, 80};

    cout << "\nADDITIONAL INSERTIONS\n";

    for (int i = 0; i < 5; i++) {
        root = insert(root, values[i]);
        cout << "Inserted: " << values[i] << endl;
    }

    // Display leaves before deletion
    int leaves[100];
    int count = 0;

    collectLeaves(root, leaves, count);

    cout << "\nLeaf Nodes in Ascending Order: ";

    for (int i = 0; i < count; i++)
        cout << leaves[i] << " ";

    // Delete all leaf nodes greater than 60.
    // Recollect leaves after every deletion.
    cout << "\n\nDELETING LEAF NODES GREATER THAN 60\n";

    while (true) {
        count = 0;

        collectLeaves(root, leaves, count);

        int value = -1;

        for (int i = 0; i < count; i++) {
            if (leaves[i] > 60) {
                value = leaves[i];
                break;
            }
        }

        if (value == -1)
            break;

        cout << "Deleting: " << value << endl;

        root = deleteNode(root, value);
    }

    // Final tree
    cout << "\nFINAL AVL TREE\n";

    cout << "Root: " << root->data << endl;
    cout << "Height: " << getHeight(root) << endl;

    cout << "Inorder: ";
    inorder(root);

    cout << "\nLevel Order with BF: ";
    levelOrder(root);

    cout << endl;

    return 0;
}