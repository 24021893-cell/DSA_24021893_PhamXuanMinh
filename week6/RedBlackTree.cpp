#include <iostream>
using namespace std;

enum Color { RED, BLACK };

struct Node {
    int key;
    Color color;
    Node *left, *right, *parent;

    Node(int value) {
        key = value;
        color = RED;
        left = right = parent = nullptr;
    }
};

class RedBlackTree {
private:
    Node* root;

    void leftRotate(Node* x) {
        Node* y = x->right;
        x->right = y->left;

        if (y->left != nullptr)
            y->left->parent = x;

        y->parent = x->parent;

        if (x->parent == nullptr)
            root = y;
        else if (x == x->parent->left)
            x->parent->left = y;
        else
            x->parent->right = y;

        y->left = x;
        x->parent = y;
    }

    void rightRotate(Node* y) {
        Node* x = y->left;
        y->left = x->right;

        if (x->right != nullptr)
            x->right->parent = y;

        x->parent = y->parent;

        if (y->parent == nullptr)
            root = x;
        else if (y == y->parent->right)
            y->parent->right = x;
        else
            y->parent->left = x;

        x->right = y;
        y->parent = x;
    }

    void fixInsert(Node* z) {
        while (z != root && z->parent->color == RED) {
            Node* parent = z->parent;
            Node* grandparent = parent->parent;

            if (parent == grandparent->left) {
                Node* uncle = grandparent->right;

                // Truong hop 1: chu va bac deu do
                if (uncle != nullptr && uncle->color == RED) {
                    parent->color = BLACK;
                    uncle->color = BLACK;
                    grandparent->color = RED;
                    z = grandparent;
                } else {
                    // Truong hop 2: z la con phai
                    if (z == parent->right) {
                        z = parent;
                        leftRotate(z);
                    }

                    // Truong hop 3: z la con trai
                    z->parent->color = BLACK;
                    z->parent->parent->color = RED;
                    rightRotate(z->parent->parent);
                }
            } else {
                Node* uncle = grandparent->left;

                // Truong hop doi xung 1
                if (uncle != nullptr && uncle->color == RED) {
                    parent->color = BLACK;
                    uncle->color = BLACK;
                    grandparent->color = RED;
                    z = grandparent;
                } else {
                    // Truong hop doi xung 2
                    if (z == parent->left) {
                        z = parent;
                        rightRotate(z);
                    }

                    // Truong hop doi xung 3
                    z->parent->color = BLACK;
                    z->parent->parent->color = RED;
                    leftRotate(z->parent->parent);
                }
            }
        }

        root->color = BLACK;
    }

    void inorder(Node* node) {
        if (node == nullptr) return;
        inorder(node->left);
        cout << node->key << (node->color == RED ? "(R) " : "(B) ");
        inorder(node->right);
    }

    bool search(Node* node, int key) {
        if (node == nullptr) return false;
        if (node->key == key) return true;
        if (key < node->key) return search(node->left, key);
        return search(node->right, key);
    }

    void destroy(Node* node) {
        if (node == nullptr) return;
        destroy(node->left);
        destroy(node->right);
        delete node;
    }

public:
    RedBlackTree() {
        root = nullptr;
    }

    ~RedBlackTree() {
        destroy(root);
    }

    void insert(int key) {
        Node* z = new Node(key);
        Node* y = nullptr;
        Node* x = root;

        // Buoc 1: chen nhu BST
        while (x != nullptr) {
            y = x;
            if (key < x->key)
                x = x->left;
            else if (key > x->key)
                x = x->right;
            else {
                delete z;
                cout << "Value already exists\n";
                return;
            }
        }

        z->parent = y;

        if (y == nullptr)
            root = z;
        else if (key < y->key)
            y->left = z;
        else
            y->right = z;

        // Buoc 2: sua vi pham quy tac do-den
        fixInsert(z);
    }

    bool searchKey(int key) {
        return search(root, key);
    }

    void displayInorder() {
        inorder(root);
        cout << "\n";
    }
};

int main() {
    RedBlackTree tree;
    int choice, key;

    do {
        cout << "\n===== RED-BLACK TREE =====\n";
        cout << "1. Insert\n";
        cout << "2. Search\n";
        cout << "3. Inorder (key and color)\n";
        cout << "0. Exit\n";
        cout << "Your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                cout << "Enter value: ";
                cin >> key;
                tree.insert(key);
                break;

            case 2:
                cout << "Enter value to search: ";
                cin >> key;
                if (tree.searchKey(key))
                    cout << "Found\n";
                else
                    cout << "Not found\n";
                break;

            case 3:
                cout << "Inorder: ";
                tree.displayInorder();
                break;

            case 0:
                break;

            default:
                cout << "Invalid choice\n";
        }
    } while (choice != 0);

    return 0;
}
