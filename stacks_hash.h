#ifndef stacks_hash_h
#define stacks_hash_h

#include <iostream>
#include <string>
#include "models.h"
using namespace std;

class undo_stack {
private:
    relief_request items[50];
    int top;

public:
    undo_stack() {
        top = -1;
    }

    bool is_empty() {
        return top == -1;
    }

   void push(relief_request req) {
        if (top >= 49) {
            cout << "undo stack is full.\n";
            return;
        }
        top++;
        items[top] = req;
    }

    bool pop(relief_request &out) {
        if (top == -1) {
            return false;
        }
        out = items[top];
        top--;
        return true;
    }
};

struct log_node {
    string message;
    log_node *next;
};

class activity_stack {
private:
    log_node *top;

public:
    activity_stack() {
        top = nullptr;
    }

    ~activity_stack() {
        while (top != nullptr) {
            log_node *temp = top;
            top = top->next;
            delete temp;
        }
    }

    void push(string msg) {
        log_node *node = new log_node{msg, top};
        top = node;
    }

    void display() {
        cout << "\n--- dispatch activity log ---\n";
        if (top == nullptr) {
            cout << "no activity logged yet.\n";
            return;
        }
        log_node *curr = top;
        int count = 0;
        while (curr != nullptr && count < 15) {
            cout << "- " << curr->message << "\n";
            curr = curr->next;
            count++;
        }
    }
};

struct hash_node {
    int id;
    string camp_name;
    string supply_type;
    string status;
    hash_node *next;
};

class status_map {
private:
    static const int table_size = 23;
    hash_node *buckets[table_size];

    int hash_func(int id) {
        int idx = id % table_size;
        if (idx < 0) idx = -idx;
        return idx;
    }

public:
    status_map() {
        for (int i = 0; i < table_size; i++) {
            buckets[i] = nullptr;
        }
    }

    ~status_map() {
        for (int i = 0; i < table_size; i++) {
            hash_node *curr = buckets[i];
            while (curr != nullptr) {
                hash_node *temp = curr;
                curr = curr->next;
                delete temp;
            }
        }
    }

    void put(int id, string camp, string supply, string status) {
        int idx = hash_func(id);
        hash_node *curr = buckets[idx];
        while (curr != nullptr) {
            if (curr->id == id) {
                curr->camp_name = camp;
                curr->supply_type = supply;
                curr->status = status;
                return;
            }
            curr = curr->next;
        }
        hash_node *node = new hash_node{id, camp, supply, status, buckets[idx]};
        buckets[idx] = node;
    }

    void update_status(int id, string new_status) {
        int idx = hash_func(id);
        hash_node *curr = buckets[idx];
        while (curr != nullptr) {
            if (curr->id == id) {
                curr->status = new_status;
                return;
            }
            curr = curr->next;
        }
    }

    void remove_key(int id) {
        int idx = hash_func(id);
        hash_node *curr = buckets[idx];
        hash_node *prev = nullptr;
        while (curr != nullptr) {
            if (curr->id == id) {
                if (prev == nullptr) buckets[idx] = curr->next;
                else prev->next = curr->next;
                delete curr;
                return;
            }
            prev = curr;
            curr = curr->next;
        }
    }

    void lookup(int id) {
        int idx = hash_func(id);
        hash_node *curr = buckets[idx];
        while (curr != nullptr) {
            if (curr->id == id) {
                cout << "\n--- request status found (bucket " << idx << ") ---\n";
                cout << "id: " << curr->id
                     << " | camp: " << curr->camp_name
                     << " | supply: " << curr->supply_type
                     << " | status: " << curr->status << "\n";
                return;
            }
            curr = curr->next;
        }
        cout << "request id " << id << " not found.\n";
    }
};

#endif