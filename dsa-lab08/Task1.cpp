// Name: Shaheer Hasan Khan
// Section: BSCS-15-D
// CMS: 543016
//
// Lab 08, Task 1: Recursive depth-first traversals (inorder, preorder, postorder).

#include <iostream>
#include <string>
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

// Builds the seven-node tree from the docx by linking nodes directly.
Node* buildSampleTree() {
    Node* root = createNode(40);
    root->left = createNode(20);
    root->right = createNode(60);
    root->left->left = createNode(10);
    root->left->right = createNode(30);
    root->right->left = createNode(50);
    root->right->right = createNode(70);
    return root;
}

// Left, Root, Right.
void inorder(Node* root) {
    if (root == nullptr) {
        return;
    }
    inorder(root->left);
    cout << root->data << " ";
    inorder(root->right);
}

// Root, Left, Right.
void preorder(Node* root) {
    if (root == nullptr) {
        return;
    }
    cout << root->data << " ";
    preorder(root->left);
    preorder(root->right);
}

// Left, Right, Root.
void postorder(Node* root) {
    if (root == nullptr) {
        return;
    }
    postorder(root->left);
    postorder(root->right);
    cout << root->data << " ";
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

// Prints the three traversals of one tree on labelled lines.
void runTest(const string& label, Node* root) {
    cout << label << endl;

    cout << "Inorder: ";
    inorder(root);
    if (root == nullptr) {
        cout << "(empty)";
    }
    cout << endl;

    cout << "Preorder: ";
    preorder(root);
    if (root == nullptr) {
        cout << "(empty)";
    }
    cout << endl;

    cout << "Postorder: ";
    postorder(root);
    if (root == nullptr) {
        cout << "(empty)";
    }
    cout << endl << endl;
}

int main() {
    Node* tree = buildSampleTree();     // As per docx instructions given.
    runTest("Seven-node tree: 40, 20, 60, 10, 30, 50, 70", tree);
    freeTree(tree);

    runTest("Empty tree (nullptr)", nullptr);   // As per docx instructions given.

    Node* single = createNode(7);       // As per docx instructions given.
    runTest("Single-node tree: 7", single);
    freeTree(single);

    return 0;
}