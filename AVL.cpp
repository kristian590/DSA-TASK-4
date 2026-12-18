
#include <iostream>
#include <algorithm>
using namespace std;
//In this program values for the tree are entered manually
// 1. Create the AVL Tree Node
struct Node {
    int key;
    Node* left;
    Node* right;
    int height;

    Node(int value) {
        key = value;
        left = nullptr;
        right = nullptr;
        height = 1;
    }
};

// 2. Get the height of a node
int getHeight(Node* node) {
    if (node == nullptr)
        return 0;

    return node->height;
}

// 3. Calculate the balance factor
int getBalance(Node* node) {
    if (node == nullptr)
        return 0;

    return getHeight(node->left) - getHeight(node->right);
}

// 4. Perform Right Rotation
Node* rightRotate(Node* y) {
    Node* x = y->left;
    Node* T2 = x->right;

    x->right = y;
    y->left = T2;

    // Update heights
    y->height = 1 + max(getHeight(y->left),
                        getHeight(y->right));

    x->height = 1 + max(getHeight(x->left),
                        getHeight(x->right));

    return x;
}

// 5. Perform Left Rotation
Node* leftRotate(Node* x) {
    Node* y = x->right;
    Node* T2 = y->left;

    y->left = x;
    x->right = T2;

    // Update heights
    x->height = 1 + max(getHeight(x->left),
                        getHeight(x->right));

    y->height = 1 + max(getHeight(y->left),
                        getHeight(y->right));

    return y;
}

// 6. Insert a new element and balance the AVL Tree
Node* insert(Node* node, int key) {

    // Perform normal BST insertion
    if (node == nullptr)
        return new Node(key);

    if (key < node->key)
        node->left = insert(node->left, key);

    else if (key > node->key)
        node->right = insert(node->right, key);

    else
        return node; // Ignore duplicate values

    // Update the height
    node->height = 1 + max(getHeight(node->left),
                           getHeight(node->right));

    // Get the balance factor
    int balance = getBalance(node);

    // LL Case
    if (balance > 1 && key < node->left->key)
        return rightRotate(node);

    // RR Case
    if (balance < -1 && key > node->right->key)
        return leftRotate(node);

    // LR Case
    if (balance > 1 && key > node->left->key) {
        node->left = leftRotate(node->left);
        return rightRotate(node);
    }

    // RL Case
    if (balance < -1 && key < node->right->key) {
        node->right = rightRotate(node->right);
        return leftRotate(node);
    }

    return node;
}
// 7. Subtree function
void printSubtree(Node* node) {
    if (node == nullptr)
        return;

    cout << node->key << " ";

    printSubtree(node->left);
    printSubtree(node->right);
}
// 8. Displays the root and subtrees
void displayTree(Node* root) {

    if (root == nullptr) {
        cout << "Tree is empty.\n";
        return;
    }

    cout << "\nRoot: " << root->key;

    cout << "\nLeft subtree: ";
    if (root->left != nullptr)
        printSubtree(root->left);
    else
        cout << "Empty";

    cout << "\nRight subtree: ";
    if (root->right != nullptr)
        printSubtree(root->right);
    else
        cout << "Empty";

    cout << endl;
}



// 10. Main function
int main() {
    Node* root = nullptr;
    int n, value;

    cout << "Enter the number of elements to be entered: ";
    cin >> n;

    for (int i = 0; i < n; i++) {
        cout << "Enter each element(one by one): ";
        cin >> value;

        root = insert(root, value);
    }

    displayTree(root);


    return 0;
}
