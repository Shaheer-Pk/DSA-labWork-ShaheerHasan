// Name: Shaheer Hasan Khan
// Section: BSCS-15-D
// CMS: 543016
//
// Lab 08, Task 6: Iterative insertion in a BST.
//
// Task 6 questions answer:
//
// 1) Nodes compared when searching for 50 in the tree built from 10, 20, 30, 40, 50:
//   5 nodes: 10, 20, 30, 40, 50. Every value is larger than the one before it, so each new
//   node goes to the right of the last one and the tree becomes a chain. The search has to
//   walk the whole chain.
//
// 2) Why this search takes longer than in a balanced tree as the number of nodes grows:
//   Search follows one path from the root, so its cost is the height of the tree. In this
//   skewed tree the height is n, so the cost grows with n: 5 nodes need 5 comparisons and
//   1000 nodes would need up to 1000. In a balanced tree each comparison discards about half
//   of the remaining nodes, so the height is about log2(n): 1000 nodes need only about 10
//   comparisons. That is O(n) against O(log n).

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

// Inserts value without recursion and returns the root. Duplicates are ignored.
Node* insertIterative(Node* root, int value) {
    if (root == nullptr) {
        return createNode(value);
    }

    Node* current = root;
    Node* parent = nullptr;

    // Walk down while remembering the parent of the current node.
    while (current != nullptr) {
        parent = current;
        if (value < current->data) {
            current = current->left;
        } else if (value > current->data) {
            current = current->right;
        } else {
            return root;
        }
    }

    // current is nullptr here, so attach the new node to the correct child of the parent.
    if (value < parent->data) {
        parent->left = createNode(value);
    } else {
        parent->right = createNode(value);
    }
    return root;
}

// From Task 5: recursive insertion, used to build the tree to compare against.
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

// From Task 4: iterative search that also counts the nodes compared.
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

// From Task 1: Left, Root, Right.
void inorder(Node* root) {
    if (root == nullptr) {
        return;
    }
    inorder(root->left);
    cout << root->data << " ";
    inorder(root->right);
}

// From Task 1: Root, Left, Right.
void preorder(Node* root) {
    if (root == nullptr) {
        return;
    }
    cout << root->data << " ";
    preorder(root->left);
    preorder(root->right);
}

// True if both trees have the same shape and the same values.
bool sameTree(Node* a, Node* b) {
    if (a == nullptr && b == nullptr) {
        return true;
    }
    if (a == nullptr || b == nullptr) {
        return false;
    }
    return a->data == b->data && sameTree(a->left, b->left) && sameTree(a->right, b->right);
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

// Prints the inorder and preorder lines of one tree.
void printTree(const string& label, Node* root) {
    cout << label << endl;
    cout << "Inorder: ";
    inorder(root);
    cout << endl;
    cout << "Preorder: ";
    preorder(root);
    cout << endl << endl;
}

int main() {
    // Same insertions as Task 5, once recursively and once iteratively.
    int values[] = {40, 20, 60, 10, 30, 50, 70, 25, 20};    // As per docx instructions given.
    Node* recursiveTree = nullptr;
    Node* iterativeTree = nullptr;
    for (int i = 0; i < 9; i++) {
        recursiveTree = insertRecursive(recursiveTree, values[i]);
        iterativeTree = insertIterative(iterativeTree, values[i]);
    }

    printTree("Recursive insertion: 40, 20, 60, 10, 30, 50, 70, 25, 20 (duplicate)", recursiveTree);
    printTree("Iterative insertion: 40, 20, 60, 10, 30, 50, 70, 25, 20 (duplicate)", iterativeTree);
    cout << "Both trees identical: " << (sameTree(recursiveTree, iterativeTree) ? "yes" : "NO")
         << endl << endl;
    freeTree(recursiveTree);
    freeTree(iterativeTree);

    // Separate tree built from increasing values, which makes it skewed.
    int increasing[] = {10, 20, 30, 40, 50};    // As per docx instructions given.
    Node* skewed = nullptr;
    for (int i = 0; i < 5; i++) {
        skewed = insertIterative(skewed, increasing[i]);
    }
    printTree("Skewed tree: 10, 20, 30, 40, 50", skewed);

    nodesCompared = 0;
    Node* result = searchIterative(skewed, 50);     // As per docx instructions given.
    cout << "Search 50: " << (result != nullptr ? "Found" : "Not found")
         << ", nodes compared: " << nodesCompared << endl;
    freeTree(skewed);

    return 0;
}