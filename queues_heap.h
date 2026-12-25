#ifndef QUEUES_HEAP_H
#define QUEUES_HEAP_H

#include <iostream>
#include "models.h"
using namespace std;


class sos_heap {
private:
    relief_request arr[200];
    int size;

    void sift_up(int i) {
        while (i > 0) {
            int parent = (i - 1) / 2;
            if (arr[parent].urgency < arr[i].urgency) {
                relief_request temp = arr[parent];
                arr[parent] = arr[i];
                arr[i] = temp;
                i = parent;
            } else {
                break;
            }
        }
    }

    void sift_down(int i) {
        while (true) {
            int left = 2 * i + 1;
            int right = 2 * i + 2;
            int largest = i;

            if (left < size && arr[left].urgency > arr[largest].urgency) {
                largest = left;
            }
            if (right < size && arr[right].urgency > arr[largest].urgency) {
                largest = right;
            }
            if (largest != i) {
                relief_request temp = arr[i];
                arr[i] = arr[largest];
                arr[largest] = temp;
                i = largest;
            } else {
                break;
            }
        }
    }

public:
    sos_heap() {
        size = 0;
    }

    bool is_empty() {
        return size == 0;
    }

    void insert(relief_request req) {
        if (size >= 200) {
            cout << "Emergency SOS Heap is full.\n";
            return;
        }
        arr[size] = req;
        sift_up(size);
        size++;
    }

    bool extract_max(relief_request &out) {
        if (size == 0) return false;
        out = arr[0];
        arr[0] = arr[size - 1];
        size--;
        if (size > 0) sift_down(0);
        return true;
    }

    bool remove_by_id(int id) {
        int idx = -1;
        for (int i = 0; i < size; i++) {
            if (arr[i].request_id == id) {
                idx = i;
                break;
            }
        }
        if (idx == -1) return false;
        arr[idx] = arr[size - 1];
        size--;
        if (idx < size) {
            sift_up(idx);
            sift_down(idx);
        }
        return true;
    }

 void display() {
        cout << "\n--- critical sos heap (total: " << size << ") ---\n";
        if (size == 0) {
            cout << "no critical sos requests waiting.\n";
            return;
        }
        for (int i = 0; i < size; i++) {
            cout << "id: " << arr[i].request_id
                 << " | camp: " << arr[i].camp_name
                 << " | supply: " << arr[i].supply_type
                 << " (" << arr[i].supply_weight << " kg)"
                 << " | urgency: " << arr[i].urgency << "\n";
        }
    }

    int export_to_array(relief_request out[], int start_idx, int max_cap) {
        int count = start_idx;
        for (int i = 0; i < size && count < max_cap; i++) {
            out[count++] = arr[i];
        }
        return count;
    }
};


struct queue_node {
    relief_request data;
    queue_node *next;
};

class supply_queue {
private:
    queue_node *front;
    queue_node *rear;

public:
    supply_queue() {
        front = nullptr;
        rear = nullptr;
    }

    ~supply_queue() {
        while (front != nullptr) {
            queue_node *temp = front;
            front = front->next;
            delete temp;
        }
    }

    bool is_empty() {
        return front == nullptr;
    }

    void enqueue(relief_request req) {
        queue_node *node = new queue_node{req, nullptr};
        if (rear == nullptr) {
            front = rear = node;
        } else {
            rear->next = node;
            rear = node;
        }
    }

    bool dequeue(relief_request &out) {
        if (front == nullptr) return false;
        queue_node *temp = front;
        out = temp->data;
        front = front->next;
        if (front == nullptr) rear = nullptr;
        delete temp;
        return true;
    }

    bool remove_by_id(int id) {
        queue_node *curr = front;
        queue_node *prev = nullptr;
        while (curr != nullptr) {
            if (curr->data.request_id == id) {
                if (prev == nullptr) front = curr->next;
                else prev->next = curr->next;
                if (curr == rear) rear = prev;
                delete curr;
                return true;
            }
            prev = curr;
            curr = curr->next;
        }
        return false;
    }

    void display() {
        cout << "\n--- Standard Supply Queue (Urgency 1-5) ---\n";
        if (front == nullptr) {
            cout << "No standard supply requests waiting.\n";
            return;
        }
        queue_node *curr = front;
        while (curr != nullptr) {
            cout << "ID: " << curr->data.request_id
                 << " | Camp: " << curr->data.camp_name
                 << " | Supply: " << curr->data.supply_type
                 << " (" << curr->data.supply_weight << " kg)"
                 << " | Urgency: " << curr->data.urgency << "\n";
            curr = curr->next;
        }
    }

    int export_to_array(relief_request out[], int start_idx, int max_cap) {
        int count = start_idx;
        queue_node *curr = front;
        while (curr != nullptr && count < max_cap) {
            out[count++] = curr->data;
            curr = curr->next;
        }
        return count;
    }
};


class pad_queue {
private:
    static const int max_pads = 5;
    relief_request pads[max_pads];
    int front;
    int rear;
    int count;

public:
    pad_queue() {
        front = 0;
        rear = -1;
        count = 0;
    }

    bool is_empty() {
        return count == 0;
    }

    bool is_full() {
        return count == max_pads;
    }

    bool enqueue(relief_request req) {
        if (is_full()) {
            cout << "All 5 drone launch pads are currently occupied.\n";
            return false;
        }
        rear = (rear + 1) % max_pads;
        pads[rear] = req;
        count++;
        return true;
    }

    bool dequeue(relief_request &out) {
        if (is_empty()) return false;
        out = pads[front];
        front = (front + 1) % max_pads;
        count--;
        return true;
    }

    void display() {
        cout << "\n--- Rapid Air-Drop Drone Launch Pads (Circular Queue: "
             << count << "/" << max_pads << ") ---\n";
        if (is_empty()) {
            cout << "All launch pads are clear.\n";
            return;
        }
        for (int i = 0; i < count; i++) {
            int idx = (front + i) % max_pads;
            cout << "Pad #" << idx + 1 << " -> ID: " << pads[idx].request_id
                 << " | Camp: " << pads[idx].camp_name
                 << " | Urgency: " << pads[idx].urgency << "\n";
        }
    }
};

#endif