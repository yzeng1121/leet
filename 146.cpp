#include <unordered_map>

using namespace std;

class LRUCache {
public:
    struct ListNode {
        int key;
        int val;
        ListNode *prev;
        ListNode *next;
    };

    unordered_map<int, ListNode*> hash;
    ListNode *head;
    ListNode *tail;

    int size;
    int capacity;

    LRUCache(int capacity) {
        this->capacity = capacity;
        size = 0;
        head = nullptr;
        tail = nullptr;
    }

    void unlink(ListNode *node) {
        if (node->prev) node->prev->next = node->next;
        else head = node->next; // node was the head

        if (node->next) node->next->prev = node->prev;
        else tail = node->prev; // node was tail

        node->prev = nullptr;
        node->next = nullptr;
    }

    void pushFront(ListNode *node) {
        node->next = head;
        node->prev = nullptr;

        if (head) head->prev = node;

        head = node;

        if (!tail) tail = node;   
    }

    
    int get(int key) {
        if (hash.find(key) == hash.end()) return -1;

        unlink(hash[key]);
        pushFront(hash[key]);

        return hash[key]->val;
    }
    
    void put(int key, int value) {
        // check that key exists before checking size
        if (hash.find(key) != hash.end()) {
            hash[key]->val = value;

            unlink(hash[key]);
            pushFront(hash[key]);
            return;
        }
        
        if (size == capacity) {
            ListNode *old = tail;

            unlink(old);
            hash.erase(old->key);
            delete old;
            size--;
        }

        hash[key] = new ListNode{key, value, nullptr, nullptr};
        pushFront(hash[key]);
        size++;
    }
};

/**
 * Your LRUCache object will be instantiated and called as such:
 * LRUCache* obj = new LRUCache(capacity);
 * int param_1 = obj->get(key);
 * obj->put(key,value);
 */