#include <iostream>
using namespace std;

class BST {

public:

    struct Node {
        int value;
        Node* left;
        Node* right;
        Node (int value, Node* l, Node* r): value(value), left(l), right(r) {}
        Node (int value) : value(value), left(nullptr), right(nullptr) {}
    };
    
    Node* rut;

    BST() : rut(nullptr) {};

    ~BST() {
        del_all(rut);
    }

    void insert(Node*& root, int val) {
        if (root == nullptr) {
            root = new Node(val);
            return;
        }

        if (val >= root->value) insert(root->right, val);
        else insert(root->left, val);
    }

    Node* search(Node* root, int val) {
        if (root == nullptr) return nullptr;

        if (root->value == val) return root;
        if (val < root->value) return search(root->left, val);
        else return search(root->right, val);
    }

    void del(Node*& root, int val) {
        if (root == nullptr) {
            return;
        }

        if (val > root->value) {
            del(root->right, val);
            return;
        }
        
        if (val < root->value) {
            del(root->left, val);
            return;
        }

        if (root->value == val) {
            // no children
            if (!root->left && !root->right) {
                delete root;
                root = nullptr;
                return;
            }
            // left child not exist
            if (!root->left) {
                Node* temp = root;
                root = root->right;
                delete temp;
                return;
            }
            // right child not exist
            if (!root->right) {
                Node* temp = root;
                root = root->left;
                delete temp;
                return;
            }
            // two children
            if (root->left && root->right){
                Node* rm = find_rm(root->left);
                root->value = rm->value;
                del (root->left, rm->value);
            }
        };
    }

    Node* find_rm(Node* root) {
        while (root->right != nullptr) 
            root = root->right;
        return root;
    }

    void print(Node* root) {
        if (root == nullptr) return;
        print(root->left);
        cout << "Value: " << root->value << endl;
        print(root->right);
    }

    void del_all(Node*& root) {
        if (root == nullptr) return;
        del_all(root->left);
        del_all(root->right);
        delete root;
    }

};

int main  () {
    BST tree;

    tree.insert(tree.rut, 10);
    tree.insert(tree.rut, 5);
    tree.insert(tree.rut, 15);
    tree.insert(tree.rut, 3);
    tree.insert(tree.rut, 7);
    tree.insert(tree.rut, 12);
    tree.insert(tree.rut, 20);

    tree.print(tree.rut);

    cout << "\nDelete 10:\n";

    tree.del(tree.rut, 10);

    tree.print(tree.rut);

    return 0;
}
