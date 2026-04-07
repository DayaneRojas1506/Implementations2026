#include <iostream>
#include <vector>
using namespace std;

// =======================
// Node definition
// =======================
struct Node {
    int key;
    Node* left;
    Node* right;

    Node(int k) : key(k), left(nullptr), right(nullptr) {}
};

// Persistent Insert

Node* insert(Node* root, int key) {
    // Create new node if empty
    if (root == nullptr) {
        return new Node(key);
    }

    // Copy current node
    Node* newNode = new Node(root->key);

    if (key < root->key) {
        newNode->left = insert(root->left, key); // new path
        newNode->right = root->right;            // reuse
    } else {
        newNode->right = insert(root->right, key);
        newNode->left = root->left;
    }

    return newNode;
}

// Busca en cada versión
bool search(Node* root, int key) {
    if (root == nullptr) return false;

    if (root->key == key) return true;

    if (key < root->key)
        return search(root->left, key);
    else
        return search(root->right, key);
}


// Inorder Traversal

void inorder(Node* root) {
    if (root == nullptr) return;

    inorder(root->left);
    cout << root->key << " ";
    inorder(root->right);
}


// Persistent Delete

Node* deleteNode(Node* root, int key) {
    if (root == nullptr) return nullptr;

    // Copy node (path copying)
    Node* newNode = new Node(root->key);

    if (key < root->key) {
        newNode->left = deleteNode(root->left, key);
        newNode->right = root->right;
    }
    else if (key > root->key) {
        newNode->right = deleteNode(root->right, key);
        newNode->left = root->left;
    }
    else {
        // === NODE FOUND ===

        // Case 1: no child
        if (root->left == nullptr && root->right == nullptr) {
            return nullptr;
        }

        // Case 2: one child
        if (root->left == nullptr) {
            return root->right;
        }
        if (root->right == nullptr) {
            return root->left;
        }

        // Case 3: two children
        Node* successor = findMin(root->right);

        newNode->key = successor->key;

        newNode->left = root->left;
        newNode->right = deleteNode(root->right, successor->key);
    }
// =======================
// Print a version
// =======================
void printVersion(Node* root, int versionNumber) {
    cout << "Version " << versionNumber << ": ";
    inorder(root);
    cout << endl;
}

// =======================
// MAIN (Testing)
// =======================
int main() {
    vector<Node*> versions;

    Node* root = nullptr;

    // Version 0: insert 10
    root = insert(root, 10);
    versions.push_back(root);

    // Version 1: insert 5
    root = insert(root, 5);
    versions.push_back(root);

    // Version 2: insert 15
    root = insert(root, 15);
    versions.push_back(root);

    // Version 3: insert 12
    root = insert(root, 12);
    versions.push_back(root);

    // =======================
    // Print all versions
    // =======================
    cout << "=== TREE VERSIONS ===" << endl;
    for (int i = 0; i < versions.size(); i++) {
        printVersion(versions[i], i);
    }

    // =======================
    // Search tests
    // =======================
    cout << "\n=== SEARCH TESTS ===" << endl;

    cout << "Search 5 in version 0: "
         << (search(versions[0], 5) ? "Found" : "Not Found") << endl;

    cout << "Search 5 in version 1: "
         << (search(versions[1], 5) ? "Found" : "Not Found") << endl;

    cout << "Search 12 in version 2: "
         << (search(versions[2], 12) ? "Found" : "Not Found") << endl;

    cout << "Search 12 in version 3: "
         << (search(versions[3], 12) ? "Found" : "Not Found") << endl;

    return 0;
}
