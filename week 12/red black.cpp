#include <iostream>
using namespace std;
const bool RED = true;
const bool BLACK = false;

struct Node {
    int key;
    bool color; 
    Node* left;
    Node* right;
};

Node* createNode(int key) {
    Node* newNode = new Node;
    newNode->key = key;
    newNode->color = RED;
    newNode->left = nullptr;
    newNode->right = nullptr;
    return newNode;
}

bool isRed(Node* x) {
    if (x == nullptr) return false;
    return x->color == RED;
}

Node* rotateLeft(Node* h) {
    Node* x = h->right;
    h->right = x->left;
    x->left = h;
    x->color = h->color;
    h->color = RED;
    return x;
}

Node* rotateRight(Node* h) {
    Node* x = h->left;
    h->left = x->right;
    x->right = h;
    x->color = h->color;
    h->color = RED;
    return x;
}

void flipColors(Node* h) {
    h->color = !h->color;
    if (h->left != nullptr) h->left->color = !h->left->color;
    if (h->right != nullptr) h->right->color = !h->right->color;
}

Node* balance(Node* h) {
    if (isRed(h->right) && !isRed(h->left)) {
        h = rotateLeft(h);
    }
    if (isRed(h->left) && isRed(h->left->left)) {
        h = rotateRight(h);
    }
    if (isRed(h->left) && isRed(h->right)) {
        flipColors(h);
    }
    return h;
}

Node* insertNode(Node* h, int key) {
    if (h == nullptr) {
        return createNode(key);
    }

    if (key < h->key) {
        h->left = insertNode(h->left, key);
    } else if (key > h->key) {
        h->right = insertNode(h->right, key);
    }

    return balance(h);
}

Node* insert(Node* root, int key) {
    root = insertNode(root, key);
    root->color = BLACK;
    return root;
}

bool search(Node* root, int key) {
    Node* curr = root;
    while (curr != nullptr) {
        if (key < curr->key) curr = curr->left;
        else if (key > curr->key) curr = curr->right;
        else return true;
    }
    return false;
}

void printInOrder(Node* root) {
    if (root == nullptr) return;
    printInOrder(root->left);
    cout << root->key << "(" << (root->color == RED ? "R" : "B") << ") ";
    printInOrder(root->right);
}

void freeTree(Node* root) {
    if (root == nullptr) return;
    freeTree(root->left);
    freeTree(root->right);
    delete root;
}

int main() {
    Node* root = nullptr;

    int arr[] = {10, 20, 30, 15, 25, 5, 1};
    int n = sizeof(arr) / sizeof(arr[0]);

    for (int i = 0; i < n; i++) {
        root = insert(root, arr[i]);
    }

    cout << "Cay LLRB duyet In-order (R = Do, B = Den):\n";
    printInOrder(root);
    cout << "\n";

    int target = 15;
    cout << "Tim " << target << ": " << (search(root, target) ? "Tim thay" : "Khong thay") << "\n";

    freeTree(root);
    return 0;
}