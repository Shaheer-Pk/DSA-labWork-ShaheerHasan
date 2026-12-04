// Name: Shaheer Hasan Khan
// Section: BSCS-15-D
// CMS: 543016
//
// Lab 08, Task 3: Iterative traversals using a stack (preorder and inorder).
//
// Task 3 questions answer:
//
// 1) Why the right child is pushed first in preorder:
//   A stack is last in, first out, and preorder must visit Root, then Left, then Right.
//   After printing a node, pushing the right child first and the left child second means the
//   left child is popped next. The right child waits underneath until the whole left subtree
//   has been finished.
//
// 2) Why a stack is used in inorder:
//   Inorder prints a node only after its whole left subtree. While moving left, the program
//   passes nodes that it must come back to later. The stack remembers them, and the most
//   recently passed node is always the next one to visit. This is the same job the call
//   stack does in the recursive version.

#include <iostream>
#include <stack>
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

// From Task 1: recursive preorder, used to compare the output.
void preorder(Node* root) {
    if (root == nullptr) {
        return;
    }
    cout << root->data << " ";
    preorder(root->left);
    preorder(root->right);
}

// From Task 1: recursive inorder, used to compare the output.
void inorder(Node* root) {
    if (root == nullptr) {
        return;
    }
    inorder(root->left);
    cout << root->data << " ";
    inorder(root->right);
}

// Root, Left, Right without recursion.
void preorderIterative(Node* root) {
    if (root == nullptr) {
        return;
    }

    stack<Node*> nodes;
    nodes.push(root);

    while (!nodes.empty()) {
        Node* current = nodes.top();
        nodes.pop();
        cout << current->data << " ";

        // Right goes in first so that left comes out first.
        if (current->right != nullptr) {
            nodes.push(current->right);
        }
        if (current->left != nullptr) {
            nodes.push(current->left);
        }
    }
}

// Left, Root, Right without recursion.
void inorderIterative(Node* root) {
    stack<Node*> nodes;
    Node* current = root;

    while (current != nullptr || !nodes.empty()) {
        // Go as far left as possible, remembering every node passed.
        while (current != nullptr) {
            nodes.push(current);
            current = current->left;
        }

        current = nodes.top();
        nodes.pop();
        cout << current->data << " ";
        current = current->right;
    }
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

// Prints the recursive and iterative traversals of one tree so they can be compared.
void runTest(const string& label, Node* root) {
    cout << label << endl;

    cout << "Preorder recursive: ";
    preorder(root);
    if (root == nullptr) {
        cout << "(empty)";
    }
    cout << endl;

    cout << "Preorder iterative: ";
    preorderIterative(root);
    if (root == nullptr) {
        cout << "(empty)";
    }
    cout << endl;

    cout << "Inorder recursive: ";
    inorder(root);
    if (root == nullptr) {
        cout << "(empty)";
    }
    cout << endl;

    cout << "Inorder iterative: ";
    inorderIterative(root);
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

    Node* single = createNode(7);
    runTest("Single-node tree: 7", single);
    freeTree(single);

    return 0;
}