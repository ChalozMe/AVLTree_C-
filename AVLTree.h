#include "Node.h"
#include <algorithm>

using namespace std;

#ifndef AVLTREE_H
#define AVLTREE_H


//The same tree must support both types of data (int and char)
class AVLTree {
private:
    Node *root;
    int height(Node *N);
    int getBalance(Node *N);
    Node* rightRotate(Node *y);
    Node* leftRotate(Node *x);
    Node* insert(Node* node, const Node& key);
    void preOrder(Node *root);
    Node* deleteRec(Node* root, const Node& key); // helper for deleteNode
    

    public:

    AVLTree() : root(nullptr) {}
    void insert(const Node& key);
    void preOrder() { preOrder(root); }
    Node* getRoot() { return root; }
    void deleteNode(const Node& key);
    Node* find(const Node& key);
};

//////////////////////////////////////////////// Functions ////////////////////////////////////////////////////////

int AVLTree::getBalance(Node *N) {
    if (N == nullptr)
        return 0;
    return height(N->left) - height(N->right);
}

int AVLTree::height(Node *N) {
    if (N == nullptr)
        return 0;
    return N->height;
}

void AVLTree::insert(const Node& key) {
    root = insert(root, key);
}

Node* AVLTree::insert(Node* node, const Node& key) {
    // Binary insert like in a normal BST
    if (node == nullptr)
        return new Node(key);

    if (key < *node)                                //use the overloaded operators in Node.h
        node->left = insert(node->left, key);
    else if (key > *node)
        node->right = insert(node->right, key);
    else 
        return node;

    node->height = 1 + max(height(node->left), height(node->right));

    // balance the node
    int balance = getBalance(node);

    //4 cases
    if (balance > 1 && key < *(node->left))         // L L
        return rightRotate(node);

    if (balance < -1 && key > *(node->right))       // R R
        return leftRotate(node);

    if (balance > 1 && key > *(node->left)) {       // L R
        node->left = leftRotate(node->left);
        return rightRotate(node);
    }

    if (balance < -1 && key < *(node->right)) {     // R L
        node->right = rightRotate(node->right);
        return leftRotate(node);
    }

    return node; 
}

Node* AVLTree::find(const Node& key) {
    Node* current = root;
    while (current != nullptr) {
        if (key == *current) {
            cout << "Node found: " << *current << "\n";
            return current;
        } else if (key < *current) {
            current = current->left;
        } else {
            current = current->right;
        }
    }
    cout << "Node not Found: " << key << "\n";
    return nullptr; // err 404
}


Node* AVLTree::deleteRec(Node* root, const Node& key) {
    if (root == nullptr)
        return nullptr;

    if (key < *root) {
        root->left = deleteRec(root->left, key);
    } 
    else if (key > *root) {
        root->right = deleteRec(root->right, key);
    } 
    else {
        if (root->left == nullptr || root->right == nullptr) {
            Node* temp = root->left ? root->left : root->right;

            if (temp == nullptr) {
                delete root;
                return nullptr;
            } else {
                // 1 child
                Node* toDelete = root;
                root = temp;   
                delete toDelete;
            }
        } else {
            // 2 child, smmallest in the right subtree
            Node* temp = root->right;
            while (temp->left != nullptr)
                temp = temp->left;

            // Copy the inorder successor's data
            root->isInt = temp->isInt;
            root->intValue = temp->intValue;
            root->charValue = temp->charValue;

            root->right = deleteRec(root->right, *temp);
        }
    }

    if (root == nullptr)
        return root;

    root->height = 1 + std::max(height(root->left), height(root->right));

    int balance = getBalance(root);

    if (balance > 1 && getBalance(root->left) >= 0)
        return rightRotate(root);

    if (balance > 1 && getBalance(root->left) < 0) {
        root->left = leftRotate(root->left);
        return rightRotate(root);
    }

    if (balance < -1 && getBalance(root->right) <= 0)
        return leftRotate(root);

    if (balance < -1 && getBalance(root->right) > 0) {
        root->right = rightRotate(root->right);
        return leftRotate(root);
    }

    return root;
}

void AVLTree::deleteNode(const Node& key) {
    root = deleteRec(root, key);
}


void AVLTree::preOrder(Node *root) {
    if (root != nullptr) {
        cout << *root << " ";
        preOrder(root->left);
        preOrder(root->right);
    }
}

Node* AVLTree::rightRotate(Node *y) {
    Node *x = y->left;
    Node *T2 = x->right;

    x->right = y;
    y->left = T2;

    // New heights
    y->height = max(height(y->left), height(y->right)) + 1;
    x->height = max(height(x->left), height(x->right)) + 1;

    // New papa!
    return x;
}

Node* AVLTree::leftRotate(Node *x) {
    Node *y = x->right;
    Node *T2 = y->left;

    y->left = x;
    x->right = T2;

    // New heights
    x->height = max(height(x->left), height(x->right)) + 1;
    y->height = max(height(y->left), height(y->right)) + 1;

    // New papa!
    return y;
}

#endif