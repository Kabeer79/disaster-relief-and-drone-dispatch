#ifndef LISTS_H
#define LISTS_H

#include <iostream>
#include <string>
#include "models.h"
using namespace std;


struct dll_node {
    relief_request data;
    dll_node *prev;
    dll_node *next;
};

class active_list {
private:
    dll_node *head;
    dll_node *tail;

public:
    active_list() {
        head = nullptr;
        tail = nullptr;
    }

    ~active_list() {
        while (head != nullptr) {
            dll_node *temp = head;
            head = head->next;
            delete temp;
        }
    }

    bool is_empty() {
        return head == nullptr;
    }

    void insert_end(relief_request req) {
        dll_node *node = new dll_node{req, tail, nullptr};
        if (head == nullptr) {
            head = tail = node;
        } else {
            tail->next = node;
            tail = node;
        }
    }

    bool remove_by_id(int id, relief_request &removed) {
        dll_node *curr = head;
        while (curr != nullptr) {
            if (curr->data.request_id == id) {
                removed = curr->data;
                if (curr->prev != nullptr) curr->prev->next = curr->next;
                else head = curr->next;

                if (curr->next != nullptr) curr->next->prev = curr->prev;
                else tail = curr->prev;

                delete curr;
                return true;
            }
            curr = curr->next;
        }
        return false;
    }

void display_forward() {
        cout << "\n--- active in-transit missions (forward) ---\n";
        if (head == nullptr) {
            cout << "no drones currently in transit.\n";
            return;
        }
        int total = 0;
        dll_node *curr = head;
        while (curr != nullptr) {
            cout << "id: " << curr->data.request_id
                 << " | camp: " << curr->data.camp_name
                 << " | supply: " << curr->data.supply_type
                 << " (" << curr->data.supply_weight << " kg)"
                 << " | urgency: " << curr->data.urgency
                 << " | pilot: " << curr->data.assigned_pilot << "\n";
            curr = curr->next;
            total++;
        }
        cout << "total active drones: " << total << "\n";
    }

    void display_backward() {
        cout << "\n--- Active In-Transit Missions (Backward) ---\n";
        if (tail == nullptr) {
            cout << "No drones currently in transit.\n";
            return;
        }
        dll_node *curr = tail;
        while (curr != nullptr) {
            cout << "ID: " << curr->data.request_id
                 << " | Camp: " << curr->data.camp_name
                 << " | Supply: " << curr->data.supply_type
                 << " (" << curr->data.supply_weight << " kg)"
                 << " | Urgency: " << curr->data.urgency
                 << " | Pilot: " << curr->data.assigned_pilot << "\n";
            curr = curr->prev;
        }
    }

    int export_to_array(relief_request out[], int start_idx, int max_cap) {
        int count = start_idx;
        dll_node *curr = head;
        while (curr != nullptr && count < max_cap) {
            out[count++] = curr->data;
            curr = curr->next;
        }
        return count;
    }
};


struct pilot_node {
    string name;
    pilot_node *next;
};

class pilot_rotation {
private:
    pilot_node *current;

public:
    pilot_rotation() {
        current = nullptr;
        add_pilot("Pilot_Alpha");
        add_pilot("Pilot_Bravo");
        add_pilot("Pilot_Charlie");
        add_pilot("Pilot_Delta");
    }

    ~pilot_rotation() {
        if (current == nullptr) return;
        pilot_node *curr = current->next;
        while (curr != current) {
            pilot_node *temp = curr;
            curr = curr->next;
            delete temp;
        }
        delete current;
        current = nullptr;
    }

    void add_pilot(string pname) {
        pilot_node *node = new pilot_node{pname, nullptr};
        if (current == nullptr) {
            node->next = node;
            current = node;
        } else {
            pilot_node *tail = current;
            while (tail->next != current) {
                tail = tail->next;
            }
            tail->next = node;
            node->next = current;
        }
    }

    string get_next_pilot() {
        if (current == nullptr) return "Unassigned";
        string pname = current->name;
        current = current->next;
        return pname;
    }

    void display_pilots() {
        cout << "\n--- On-Duty Pilot Shift Rotation (Circular List) ---\n";
        if (current == nullptr) {
            cout << "No pilots available.\n";
            return;
        }
        pilot_node *curr = current;
        do {
            cout << curr->name << " -> ";
            curr = curr->next;
        } while (curr != current);
        cout << "(back to " << current->name << ")\n";
    }
};

#endif