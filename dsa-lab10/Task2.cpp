// Name: Shaheer Hasan Khan
// Registration No: 543016
// Section: BSCS-15-D
//
// Lab 10, Task 2: AVL insertion with LL, RR, LR and RL rotations.

#include <iostream>
#include <string>
using namespace std;

struct Node {
    int data;
    Node *left, *right;
    int height;
};

// Makes a new leaf node (height 1).
Node* newNode(int value) {
    Node* n = new Node;
    n->data = value;
    n->left = nullptr;
    n->right = nullptr;
    n->height = 1;
    return n;
}

// Height of an empty subtree is 0.
int height(Node* n) {
    if (n == nullptr) {
        return 0;
    }
    else {
        return n->height;
    }
}

// Balance factor = left height - right height.
int balanceFactor(Node* n) {
    return (n == nullptr) ? 0 : height(n->left) - height(n->right);     // A much better way instead of above verbose way
}

// A helper function to avoid repitition
void updateHeight(Node* n) {
    n->height = 1 + max(height(n->left), height(n->right));
}

// Right rotation, returns the new subtree root.
Node* rightRotate(Node* root) {
    Node* newRoot = root->left;
    root->left = newRoot->right;
    newRoot->right = root;

    updateHeight(root);         // old root first, it is now the lower node
    updateHeight(newRoot);
    return newRoot;
}

// Left rotation, returns the new subtree root.
Node* leftRotate(Node* root) {
    Node* newRoot = root->right;
    root->right = newRoot->left;
    newRoot->left = root;

    updateHeight(root);
    updateHeight(newRoot);
    return newRoot;
}

// Insert like a BST, then fix the balance on the way back up.
Node* insertAVL(Node* root, int value) {
    if (root == nullptr) {
        return newNode(value);
    }
    if (value < root->data) {
        root->left = insertAVL(root->left, value);
    } else if (value > root->data) {
        root->right = insertAVL(root->right, value);
    } else {
        return root;            // duplicate, ignore
    }

    updateHeight(root);
    int bf = balanceFactor(root);

    if (bf > 1) {
        // left heavy
        if (balanceFactor(root->left) < 0) {
            root->left = leftRotate(root->left);    // LR case, fix the child first
        }
        return rightRotate(root);                   // LL case (or second half of LR)
    }
    if (bf < -1) {
        // right heavy
        if (balanceFactor(root->right) > 0) {
            root->right = rightRotate(root->right); // RL case, fix the child first
        }
        return leftRotate(root);                    // RR case (or second half of RL)
    }
    return root;
}

// Preorder traversal (traditional recursive style)
void preorder(Node* root) {
    if (root == nullptr) {
        return;
    }
    cout << root->data << " ";
    preorder(root->left);
    preorder(root->right);
}

// Inorder traversal (traditional recursive style)
void inorder(Node* root) {
    if (root == nullptr) {
        return;
    }
    inorder(root->left);
    cout << root->data << " ";
    inorder(root->right);
}

// True if every node has a balance factor of -1, 0 or 1.
bool isBalanced(Node* root) {
    if (root == nullptr) {
        return true;
    }
    int bf = balanceFactor(root);
    if (bf < -1 || bf > 1) {
        return false;
    }
    return isBalanced(root->left) && isBalanced(root->right);
}

// Prints key, height and balance factor of every node (inorder).
void printNodes(Node* root) {
    if (root == nullptr) {
        return;
    }
    printNodes(root->left);
    cout << "  key " << root->data << "  height " << root->height
         << "  balance " << balanceFactor(root) << endl;
    printNodes(root->right);
}

// Frees every node (postorder).
void freeTree(Node* root) {
    if (root == nullptr) {
        return;
    }
    freeTree(root->left);
    freeTree(root->right);
    delete root;
}

// Builds a fresh tree from one sequence and prints the results.
// Wrote this to lighten main() code and keep it clean
void runSequence(const string& label, int values[], int count, const string& note) {
    cout << label << endl;
    cout << "  Imbalance / fix: " << note << endl;

    Node* root = nullptr;
    for (int i = 0; i < count; i++) {
        root = insertAVL(root, values[i]);
    }

    cout << "  Preorder: ";
    preorder(root);
    cout << endl << "  Inorder:  ";
    inorder(root);
    cout << endl;
    printNodes(root);
    cout << "  All nodes balanced: " << (isBalanced(root) ? "yes" : "NO") << endl << endl;

    freeTree(root);
}

int main() {
    int a[] = {30, 20, 10};
    int b[] = {10, 20, 30};
    int c[] = {30, 10, 20};
    int d[] = {10, 30, 20};

    runSequence("(a) 30, 20, 10", a, 3, "node 30 is left-left heavy, one right rotation at 30");
    runSequence("(b) 10, 20, 30", b, 3, "node 10 is right-right heavy, one left rotation at 10");
    runSequence("(c) 30, 10, 20", c, 3, "node 30 is left-right heavy, left rotate 10 then right rotate 30");
    runSequence("(d) 10, 30, 20", d, 3, "node 10 is right-left heavy, right rotate 30 then left rotate 10");

    cout << "Duplicate check: insert 10, 10, 10" << endl;
    Node* root = nullptr;
    root = insertAVL(root, 10);
    root = insertAVL(root, 10);
    root = insertAVL(root, 10);
    cout << "  Inorder: ";
    inorder(root);
    cout << endl;
    freeTree(root);

    return 0;
}