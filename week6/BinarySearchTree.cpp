#include <iostream>
using namespace std;

struct Node {
    int key;
    Node *left, *right;

    Node(int value) {
        key = value;
        left = right = nullptr;
    }
};

Node* insertNode(Node* root, int key) {
    if (root == nullptr) return new Node(key);

    if (key < root->key)
        root->left = insertNode(root->left, key);
    else if (key > root->key)
        root->right = insertNode(root->right, key);

    return root;
}

bool searchNode(Node* root, int key) {
    if (root == nullptr) return false;
    if (root->key == key) return true;

    if (key < root->key)
        return searchNode(root->left, key);

    return searchNode(root->right, key);
}

Node* findMin(Node* root) {
    while (root != nullptr && root->left != nullptr)
        root = root->left;
    return root;
}

Node* deleteNode(Node* root, int key) {
    if (root == nullptr) return nullptr;

    if (key < root->key) {
        root->left = deleteNode(root->left, key);
    } else if (key > root->key) {
        root->right = deleteNode(root->right, key);
    } else {
        // Truong hop 1: khong co con trai
        if (root->left == nullptr) {
            Node* temp = root->right;
            delete root;
            return temp;
        }

        // Truong hop 2: khong co con phai
        if (root->right == nullptr) {
            Node* temp = root->left;
            delete root;
            return temp;
        }

        // Truong hop 3: co ca hai con
        Node* temp = findMin(root->right);
        root->key = temp->key;
        root->right = deleteNode(root->right, temp->key);
    }

    return root;
}

void inorder(Node* root) {
    if (root == nullptr) return;
    inorder(root->left);
    cout << root->key << " ";
    inorder(root->right);
}

void preorder(Node* root) {
    if (root == nullptr) return;
    cout << root->key << " ";
    preorder(root->left);
    preorder(root->right);
}

void postorder(Node* root) {
    if (root == nullptr) return;
    postorder(root->left);
    postorder(root->right);
    cout << root->key << " ";
}

void freeTree(Node* root) {
    if (root == nullptr) return;
    freeTree(root->left);
    freeTree(root->right);
    delete root;
}

int main() {
    Node* root = nullptr;
    int choice, key;

    do {
        cout << "\n===== BINARY SEARCH TREE =====\n";
        cout << "1. Insert\n";
        cout << "2. Search\n";
        cout << "3. Delete\n";
        cout << "4. Inorder\n";
        cout << "5. Preorder\n";
        cout << "6. Postorder\n";
        cout << "0. Exit\n";
        cout << "Your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                cout << "Enter value: ";
                cin >> key;
                root = insertNode(root, key);
                break;

            case 2:
                cout << "Enter value to search: ";
                cin >> key;
                if (searchNode(root, key))
                    cout << "Found\n";
                else
                    cout << "Not found\n";
                break;

            case 3:
                cout << "Enter value to delete: ";
                cin >> key;
                root = deleteNode(root, key);
                break;

            case 4:
                cout << "Inorder: ";
                inorder(root);
                cout << "\n";
                break;

            case 5:
                cout << "Preorder: ";
                preorder(root);
                cout << "\n";
                break;

            case 6:
                cout << "Postorder: ";
                postorder(root);
                cout << "\n";
                break;

            case 0:
                break;

            default:
                cout << "Invalid choice\n";
        }
    } while (choice != 0);

    freeTree(root);
    return 0;
}
