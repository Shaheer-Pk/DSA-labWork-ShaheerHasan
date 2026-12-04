// Name: Shaheer Hasan Khan
// Section: BSCS-15-D
// CMS: 543016
//
// Lab 08, Task 2: Level-order traversal using a queue.

#include <iostream>
#include <queue>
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

// Visits nodes level by level, left to right.
void levelOrder(Node* root) {
    if (root == nullptr) {
        return;
    }

    queue<Node*> nodes;
    nodes.push(root);

    while (!nodes.empty()) {
        Node* current = nodes.front();
        nodes.pop();
        cout << current->data << " ";

        if (current->left != nullptr) {
            nodes.push(current->left);
        }
        if (current->right != nullptr) {
            nodes.push(current->right);
        }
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

// Prints the level-order traversal of one tree.
void runTest(const string& label, Node* root) {
    cout << label << endl;
    cout << "Level-order: ";
    levelOrder(root);
    if (root == nullptr) {
        cout << "(empty)";
    }
    cout << endl << endl;
}

int main() {
    Node* tree = buildSampleTree();     // As per docx instructions given.
    runTest("Seven-node tree (expected: 40 20 60 10 30 50 70)", tree);
    freeTree(tree);

    runTest("Empty tree (nullptr)", nullptr);   // As per docx instructions given.

    Node* single = createNode(7);       // As per docx instructions given.
    runTest("Single-node tree: 7", single);
    freeTree(single);

    return 0;
}