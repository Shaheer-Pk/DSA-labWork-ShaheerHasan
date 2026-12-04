// Name: Shaheer Hasan Khan
// Section: BSCS-15-D
// CMS: 543016
//
// Lab 08, Task 5: Recursive insertion in a BST.

#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* left;
    Node* right;
};

// Creates a node with no children.
Node* createNode(int value) {
    Node* node = new Node;
    node->data = value;
    node->left = nullptr;
    node->right = nullptr;
    return node;
}

// Inserts value into the subtree and returns the root of that subtree. Duplicates are ignored.
Node* insertRecursive(Node* root, int value) {
    if (root == nullptr) {
        return createNode(value);
    }

    if (value < root->data) {
        root->left = insertRecursive(root->left, value);
    } else if (value > root->data) {
        root->right = insertRecursive(root->right, value);
    }
    return root;
}

// From Task 4: returns the node holding key, or nullptr.
Node* searchRecursive(Node* root, int key) {
    if (root == nullptr) {
        return nullptr;
    }
    if (key == root->data) {
        return root;
    }
    if (key < root->data) {
        return searchRecursive(root->left, key);
    }
    return searchRecursive(root->right, key);
}

// From Task 1: Left, Root, Right. A BST gives sorted order here.
void inorder(Node* root) {
    if (root == nullptr) {
        return;
    }
    inorder(root->left);
    cout << root->data << " ";
    inorder(root->right);
}

// Frees every node (postorder, children before the parent).
void freeTree(Node* root) {
    if (root == nullptr) {
        return;
    }
    freeTree(root->left);
    freeTree(root->right);
    delete root;
}

int main() {
    Node* root = nullptr;

    int values[] = {40, 20, 60, 10, 30, 50, 70};    // As per docx instructions given.
    for (int i = 0; i < 7; i++) {
        root = insertRecursive(root, values[i]);
    }
    cout << "After inserting 40, 20, 60, 10, 30, 50, 70" << endl;
    cout << "Inorder: ";
    inorder(root);
    cout << endl << endl;

    root = insertRecursive(root, 25);   // As per docx instructions given.
    cout << "After inserting 25" << endl;
    cout << "Inorder: ";
    inorder(root);
    cout << endl << endl;

    root = insertRecursive(root, 20);   // As per docx instructions given.
    cout << "After inserting 20 again (duplicate, ignored)" << endl;
    cout << "Inorder: ";
    inorder(root);
    cout << endl << endl;

    cout << "Search 25: " << (searchRecursive(root, 25) != nullptr ? "Found" : "Not found") << endl;

    freeTree(root);
    return 0;
}