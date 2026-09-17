#include <iostream>
#include <string>
#include <cmath>
#include <array>
#include <utility>
using namespace std;

struct Node{
    string key;
    string val;
    Node* next;

    Node(const string& k, string v) : key(k), val(v), next(nullptr) {}
};

class ChainHT {
    private:
        int size;
        Node** table;
        
        int hash_func(string str, int ht_size) {
            // assume ascii size of 128
            int size = 128;
            int len = str.length();
            long sum = 0;
            for (int i = 0; i < len; i++) {
                sum += size * len * static_cast<int>(str[i]);
            }
            long res = pow(size, len) + sum;
            return static_cast<int>(res % ht_size);
        }

    public:
        ChainHT (int size) {
            if (size > 0) {
                this->size = size;
                table = new Node*[size];
                for (int i = 0; i < size; i++) {
                    table[i] = nullptr;
                }
            }
        }
        
        ~ChainHT () {
            for (int i = 0; i < size; i++) {
                Node* cur = table[i];
                while (cur != nullptr) {
                    Node* temp = cur;
                    cur = cur->next;
                    delete temp;
                }
            }
            delete[] table;
        }

        void insert(string key, string value) {
            int pos = hash_func(key, size);
            Node* neo = new Node(key, value);
            if (table[pos] == nullptr) {
                table[pos] = neo;
                return;
            }
            Node* cur = table[pos];
            if (cur->key == key) {
                    cur->val = value;
                    return;
                }
            while(cur->next != nullptr) {
                // update val
                if (cur->next->key == key) {
                    cur->next->val = value;
                    return;
                }
                cur = cur->next;
            }
            cur->next = neo;
        }

        string* search(string key) {
            int pos = hash_func(key, size);
            Node* cur = table[pos];
            while(cur != nullptr) {
                    // update val
                if (cur->key == key) {
                    return &cur->val;
                }
                cur = cur->next;
            }
            cout << "Value not found.\n";
            return nullptr;
        }

        bool is_duplicate(string key){
            if (search(key) == nullptr) return 0;
            return 1;
        }

        pair<string*, int> find_mode() {
            int max = -1;
            string* val = nullptr;
            for (int i = 0; i < size; i++) {
                Node* cur = table[i];
                int count = 0;
                if (cur == nullptr) continue;
                while (cur != nullptr) {
                    count++;
                    if (count > max && val != &cur->val) {
                        max = count;
                        val = &cur->val;
                    }
                    cur = cur->next;
                }
            }
            return {val, max};
        }

        void del(string key) {
            int pos = hash_func(key, size);
            Node*& head = table[pos];

            if (table[pos] == nullptr) {
                cout << "No such node with this key.\n";
                return;
            }
            Node* prev = nullptr;
            Node* cur = head;

            while (cur != nullptr) {
                if (cur->key == key) {
                    Node* temp = cur;
                    cur = cur->next;

                    // is temp is first node
                    if (prev == nullptr) {
                        head = cur;
                    } else prev->next = cur;

                    delete temp;
                } else {
                    prev = cur;
                    cur = cur->next;
                }
            }
        }

        void print() {
            for (int i = 0; i < size; i++) {
                    cout << "Bucket no. " << i << ": " << endl;
                if (table[i] == nullptr) {
                    cout << "empty bucket." << endl;
                    continue;
                }
                Node* cur = table[i];
                while (cur != nullptr) {
                    cout << "Key: " << cur-> key << "; Value: " <<  cur->val << endl;
                    cur = cur->next;
                }
            }
        }
};

int main() {
    // add test n shit

    return 0;
}


