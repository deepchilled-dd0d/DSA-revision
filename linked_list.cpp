#include <iostream>
#include <limits>

using namespace std;
constexpr int INT_MIN = numeric_limits<int>::min();
constexpr int INT_MAX = numeric_limits<int>::max();

struct Node{
    int data;
    Node* next;
};

class LinkedList {

public:

Node* head = nullptr;
Node* tail = nullptr;

void upd_tail(Node* cur) {
    if(cur->next == nullptr) 
        tail = cur;
}

void insert(Node*& head, int x){
    Node* neo = new Node{x, nullptr};
    if (head == nullptr) {
        head = tail = neo;
        return;
    }
    Node* cur = head;
    while (cur->next != nullptr) {
        cur = cur->next;
    }
    cur->next = neo;
   upd_tail(cur->next);
}

void del(Node*& head, int x) {
    if (head == nullptr) return;

    Node* cur = head;
    Node* prev = nullptr;
    
    while (cur != nullptr) {
        if (cur->data == x) {
            Node* temp = cur;
            cur = cur->next;

            // if temp is first node
            if (prev == nullptr) {
                head = cur;
            } else prev->next = cur;

            // if cur is last node
            if (temp == tail) {
                tail = prev;
            } 

            delete temp;
        } else {
            prev = cur;
            cur = cur->next;
        }
    }
}

Node* search(Node* head, int x){
    if (head == nullptr) {
        return nullptr;
    }
    Node* cur = head;

    while(cur != nullptr) {
        if (cur->data == x) {
            return cur;
        }
        cur = cur->next;
    }
    cout << "node doesn't exist.";
    return nullptr;
}

Node* pred(Node* head, Node* x) {
    if(x == nullptr || search(head, x->data) == nullptr) {
        cout << "value doesn't exist.";
        return nullptr;
    }
    int ref = INT_MIN;
    Node* pred  = nullptr;
    Node* cur = head;
    while (cur != nullptr) {
        if (cur->data >= ref && cur->data < x->data) {
            pred = cur;
            ref = cur->data;
        }
        cur = cur->next;
    }
    return pred;
}

Node* suc(Node* head, Node* x){
    if(x == nullptr || search(head, x->data) == nullptr) {
        cout << "value doesn't exist.";
        return nullptr;
    }

    int ref = INT_MAX;
    Node* suc= nullptr;
    Node* cur = head;
    while (cur != nullptr){
        if (cur->data <= ref && cur->data > x->data) {
            suc = cur;
            ref = cur->data;
        }
        cur = cur->next;
    }
    return suc;
}

Node* min(Node* head) {
    if (head == nullptr) {
        return nullptr;
    }
    Node* cur = head;
    int min = INT_MAX;
    Node* minn = head;
    while(cur != nullptr) {
        if (cur->data < min) {
            minn = cur;
            min = cur->data;
        }
        cur = cur->next;
    }
    return minn;
}

Node* max(Node* head) {
    if (head == nullptr) {
        return nullptr;
    }
    Node* cur = head;
    int max = INT_MIN;
    Node* maxx = head;
    while(cur!= nullptr) {
        if (cur->data > max) {
            max = cur->data;
            maxx = cur;
        }
        cur = cur->next;
    }
    return maxx;
}

void reverse_manual(Node*& head) {
    Node* prev = nullptr;
    Node* cur = head;
    tail = head;
    while (cur != nullptr) {
        Node* next = cur->next;
        cur->next = prev;
        prev = cur;
        cur = next;
    }
    head = prev;
}

void print() {
    if (head != nullptr) cout << "Empty list." << endl;
    Node* cur = head;
    while (cur != nullptr) {
        cout << "Value: " << cur->data << endl;
        cur = cur->next;
    }
}
};

int main() {
    return 0;
}