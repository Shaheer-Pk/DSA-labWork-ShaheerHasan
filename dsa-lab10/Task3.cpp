// Name: Shaheer Hasan Khan
// Registration No: 543016
// Section: BSCS-15-D
//
// Lab 10, Task 3: AVL insertion and deletion with rebalancing.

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
    return (n == nullptr) ? 0 : n->height;
}

// Balance factor = left height - right height.
int balanceFactor(Node* n) {
    return (n == nullptr) ? 0 : height(n->left) - height(n->right);
}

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

// Updates the height, then rotates if the node is out of balance.
// The rotation is picked from the child's balance factor, never from the key.
Node* rebalance(Node* root) {
    updateHeight(root);
    int bf = balanceFactor(root);

    if (bf > 1) {
        // left heavy: child bf >= 0 needs one right rotation, otherwise left then right
        if (balanceFactor(root->left) < 0) {
            root->left = leftRotate(root->left);
        }
        return rightRotate(root);
    }
    if (bf < -1) {
        // right heavy: child bf <= 0 needs one left rotation, otherwise right then left
        if (balanceFactor(root->right) > 0) {
            root->right = rightRotate(root->right);
        }
        return leftRotate(root);
    }
    return root;                // already balanced
}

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
    return rebalance(root);
}

// Smallest node in a subtree (inorder successor helper).
Node* findMin(Node* root) {
    while (root->left != nullptr) {
        root = root->left;
    }
    return root;
}

// BST delete first, then rebalance every ancestor on the way back up.
Node* deleteAVL(Node* root, int value) {
    if (root == nullptr) {
        return nullptr;                  // empty tree or key not found
    }

    if (value < root->data) {
        root->left = deleteAVL(root->left, value);
    } else if (value > root->data) {
        root->right = deleteAVL(root->right, value);
    } else {
        if (root->left == nullptr) {
            Node* child = root->right;   // leaf or only a right child
            delete root;
            return child;
        }
        if (root->right == nullptr) {
            Node* child = root->left;    // only a left child
            delete root;
            return child;
        }
        // two children: copy the successor key, then delete the successor
        Node* successor = findMin(root->right);
        root->data = successor->data;
        root->right = deleteAVL(root->right, successor->data);
    }
    return rebalance(root);
}

void preorder(Node* root) {
    if (root == nullptr) {
        return;
    }
    cout << root->data << " ";
    preorder(root->left);
    preorder(root->right);
}

void inorder(Node* root) {
    if (root == nullptr) {
        return;
    }
    inorder(root->left);
    cout << root->data << " ";
    inorder(root->right);
}

// Prints key, height and balance factor of every node (inorder).
void printNodes(Node* root) {
    if (root == nullptr) {
        return;
    }
    printNodes(root->left);
    cout << "key " << root->data << " height " << root->height
         << "balance " << balanceFactor(root) << endl;
    printNodes(root->right);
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

// Frees every node (postorder).
void freeTree(Node* root) {
    if (root == nullptr) {
        return;
    }
    freeTree(root->left);
    freeTree(root->right);
    delete root;
}

// Prints traversals, node details and the balance check.
void report(Node* root) {
    cout << "Preorder: ";
    preorder(root);
    cout << endl << "Inorder:  ";
    inorder(root);
    cout << endl;
    printNodes(root);
    cout << "All nodes balanced: " << (isBalanced(root) ? "yes" : "NO") << endl;
}

int main() {
    Node* root = nullptr;

    cout << "Insert 30, 20, 40, 10, 25, 50, 5" << endl;
    int values[] = {30, 20, 40, 10, 25, 50, 5};
    for (int v : values) {
        root = insertAVL(root, v);
    }
    report(root);

    cout << "\nDelete 50" << endl;
    cout << "40 becomes a leaf, so 30 is left heavy (balance 2)." << endl;
    cout << "Its left child 20 has balance 1, so one right rotation at 30." << endl;
    root = deleteAVL(root, 50);
    report(root);

    cout << "\nDelete 40" << endl;
    cout << "Every ancestor stays within -1..1, so no rotation is needed." << endl;
    root = deleteAVL(root, 40);
    report(root);

    freeTree(root);
    root = nullptr;

    cout << "\nDelete a missing key" << endl;
    root = insertAVL(root, 20);
    root = insertAVL(root, 10);
    root = insertAVL(root, 30);
    root = deleteAVL(root, 99);
    report(root);
    freeTree(root);
    root = nullptr;

    cout << "\nDelete from an empty tree" << endl;
    root = deleteAVL(root, 10);
    cout << "  Root is nullptr: " << (root == nullptr ? "yes" : "no") << endl;

    cout << "\nDelete the only node in a tree" << endl;
    root = insertAVL(root, 10);
    root = deleteAVL(root, 10);
    cout << "  Root is nullptr: " << (root == nullptr ? "yes" : "no") << endl;

    // Heavy child with balance 0: tree is 30 (20 (10, 25), 40), delete 40.
    // 30 becomes left heavy and its left child 20 has balance 0.
    cout << "\nHeavy child with balance 0: insert 30, 20, 40, 10, 25 then delete 40" << endl;
    int t[] = {30, 20, 40, 10, 25};
    for (int v : t) {
        root = insertAVL(root, v);
    }
    root = deleteAVL(root, 40);
    cout << "30 is left heavy and child 20 has balance 0, so one right rotation." << endl;
    cout << "Why single: with balance 0 the child's right subtree (the inner one) is not" << endl;
    cout << "taller than its left, so after the rotation 30 gets that subtree as its left" << endl;
    cout << "child and stays balanced. The double rotation is only for balance < 0." << endl;
    report(root);

    freeTree(root);         // release every remaining node before exit
    return 0;
}