// Name: Shaheer Hasan Khan
// Section: BSCS-15-D
// CMS: 543016
//
// Lab 08, Task 4: Searching in a BST (recursive and iterative).
//
// Task 4 questions answer:
//
// 1) Nodes compared when searching for 25:
//   40, then 20, then 30 (3 nodes). 25 < 40 so go left to 20, 25 > 20 so go right to 30,
//   25 < 30 so go left, which is nullptr. The key is not in the tree, so the result is
//   Not found.

#include <iostream>
#include <string>
using namespace std;

struct Node {
    int data;
    Node* left;
    Node* right;
};

// Counts how many nodes the current search compared the key with.
int nodesCompared = 0;

// Creates a node with no children.
Node* createNode(int value) {
    Node* node = new Node;
    node->data = value;
    node->left = nullptr;
    node->right = nullptr;
    return node;
}

// Builds the BST from Task 1 by linking nodes directly.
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

// Returns the node holding key, or nullptr. Follows one path from the root.
Node* searchRecursive(Node* root, int key) {
    if (root == nullptr) {
        return nullptr;
    }

    nodesCompared++;
    if (key == root->data) {
        return root;
    }
    if (key < root->data) {
        return searchRecursive(root->left, key);
    }
    return searchRecursive(root->right, key);
}

// Same search with a loop instead of recursion.
Node* searchIterative(Node* root, int key) {
    Node* current = root;

    while (current != nullptr) {
        nodesCompared++;
        if (key == current->data) {
            return current;
        }
        if (key < current->data) {
            current = current->left;
        } else {
            current = current->right;
        }
    }
    return nullptr;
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

// Searches for one key with both versions and prints the result.
void runSearch(const string& label, Node* root, int key) {
    cout << label << endl;

    nodesCompared = 0;
    Node* result = searchRecursive(root, key);
    cout << "Recursive: " << (result != nullptr ? "Found" : "Not found")
         << ", nodes compared: " << nodesCompared << endl;

    nodesCompared = 0;
    result = searchIterative(root, key);
    cout << "Iterative: " << (result != nullptr ? "Found" : "Not found")
         << ", nodes compared: " << nodesCompared << endl << endl;
}

int main() {
    Node* tree = buildSampleTree();

    runSearch("Search 40", tree, 40);   // As per docx instructions given.
    runSearch("Search 10", tree, 10);   // As per docx instructions given.
    runSearch("Search 70", tree, 70);   // As per docx instructions given.
    runSearch("Search 25", tree, 25);   // As per docx instructions given.
    freeTree(tree);

    runSearch("Search 40 in an empty tree", nullptr, 40);   // As per docx instructions given.

    return 0;
}