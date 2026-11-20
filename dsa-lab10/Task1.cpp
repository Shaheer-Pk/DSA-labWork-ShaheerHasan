// Name: Shaheer Hasan Khan
// Registration No: 543016
// Section: BSCS-15-D
//
// Lab 10, Task 1: BST deletion

#include <iostream>
#include <string>
using namespace std;

struct Node {
    int data;
    Node *left, *right;
    int height;              // not used in Task 1, kept so the struct matches the lab (it was included in the docx file)
};

// Makes a new leaf node.
Node* newNode(int value) {
    Node* n = new Node;
    n->data = value;
    n->left = nullptr;
    n->right = nullptr;
    n->height = 1;
    return n;
}

// Normal BST insert, here duplicates are ignored.
Node* insertBST(Node* root, int value) {
    if (root == nullptr) {
        return newNode(value);
    }
    if (value < root->data) {
        root->left = insertBST(root->left, value);
    } else if (value > root->data) {
        root->right = insertBST(root->right, value);
    }
    return root;
}

// Helper method: smallest node in a subtree (the inorder successor of its parent).
// (This method was made as per Task 1 instructions to include a small helper method which finds inorder sucessor)
Node* findMin(Node* root) {
    while (root->left != nullptr) {
        root = root->left;
    }
    return root;
}

// Deletes value from the tree and returns the updated subtree root.
Node* deleteBST(Node* root, int value) {
    if (root == nullptr) {
        return nullptr;                  // empty tree or key not found case, nothing changes
    }

    if (value < root->data) {
        root->left = deleteBST(root->left, value);      // Recursive call
    } else if (value > root->data) {
        root->right = deleteBST(root->right, value);    // Recurisve call
    } else {
        // found the node to remove
        if (root->left == nullptr) {
            // only a right child
            Node* child = root->right;
            delete root;
            return child;
        }
        if (root->right == nullptr) {
            // only a left child
            Node* child = root->left;
            delete root;
            return child;
        }
        // This means we have two childrens so copy the successor's key here, then delete the successor
        Node* successor = findMin(root->right);
        root->data = successor->data;
        root->right = deleteBST(root->right, successor->data);
    }
    return root;
}

// Appends the inorder traversal to a string so we can compare it with a prediction.
void inorderToString(Node* root, string& out) {
    if (root == nullptr) {
        return;
    }
    inorderToString(root->left, out);
    out += to_string(root->data) + " ";
    inorderToString(root->right, out);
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

// Deletes one value, then prints the case, the prediction and the real inorder.
void deleteStep(Node*& root, int value, const string& deletionCase, const string& predicted) {
    cout << "Delete " << value << " (" << deletionCase << ")" << endl;
    cout << "  Predicted inorder: " << predicted << endl;

    root = deleteBST(root, value);

    string actual;
    inorderToString(root, actual);
    cout << "  Actual inorder:    " << actual;
    cout << (actual == predicted + " " ? "[match]" : "[MISMATCH]") << endl;
}

int main() {
    Node* root = nullptr;

    cout << "Build the tree: 50, 30, 70, 20, 40, 60, 80, 65" << endl;
    int values[] = {50, 30, 70, 20, 40, 60, 80, 65};
    for (int v : values) {
        root = insertBST(root, v);
    }
    string start;
    inorderToString(root, start);
    cout << "Inorder: " << start << endl;

    cout << "\nDelete 20, 60 and 50 in order" << endl;
    deleteStep(root, 20, "leaf", "30 40 50 60 65 70 80");
    deleteStep(root, 60, "one child, 65 moves up", "30 40 50 65 70 80");
    deleteStep(root, 50, "two children, successor is 65", "30 40 65 70 80");

    cout << "\nDelete a key that is not in the tree" << endl;
    deleteStep(root, 99, "missing key, tree unchanged", "30 40 65 70 80");

    freeTree(root);
    root = nullptr;

    cout << "\nDelete from an empty tree" << endl;
    root = deleteBST(root, 10);
    cout << (root == nullptr ? "Still empty, nothing crashed." : "Unexpected node") << endl;

    cout << "\nDelete the only node in a tree" << endl;
    root = insertBST(root, 10);
    root = deleteBST(root, 10);
    cout << "Root is nullptr: " << (root == nullptr ? "yes" : "no") << endl;

    freeTree(root);         // nothing left, but safe to call
    return 0;
}