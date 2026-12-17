#ifndef tree_sort_h
#define tree_sort_h

#include <iostream>
#include <chrono>
#include "models.h"
using namespace std;

struct avl_node {
    relief_request data;
    avl_node *left;
    avl_node *right;
    int height;
};

struct bench_node {
    relief_request data;
    bench_node *next;
};

class archive_avl {
private:
    avl_node *root;

    int get_height(avl_node *n) {
        if (n == nullptr) return 0;
        return n->height;
    }

    int max_val(int a, int b) {
        if (a > b) return a;
        return b;
    }

    int get_balance(avl_node *n) {
        if (n == nullptr) return 0;
        return get_height(n->left) - get_height(n->right);
    }

    avl_node* rotate_right(avl_node *y) {
        avl_node *x = y->left;
        avl_node *t2 = x->right;

        x->right = y;
        y->left = t2;

        y->height = 1 + max_val(get_height(y->left), get_height(y->right));
        x->height = 1 + max_val(get_height(x->left), get_height(x->right));
        return x;
    }

    avl_node* rotate_left(avl_node *x) {
        avl_node *y = x->right;
        avl_node *t2 = y->left;

        y->left = x;
        x->right = t2;

        x->height = 1 + max_val(get_height(x->left), get_height(x->right));
        y->height = 1 + max_val(get_height(y->left), get_height(y->right));
        return y;
    }

    avl_node* insert_rec(avl_node *node, relief_request req) {
        if (node == nullptr) {
            return new avl_node{req, nullptr, nullptr, 1};
        }

        if (req.request_id < node->data.request_id) {
            node->left = insert_rec(node->left, req);
        } else if (req.request_id > node->data.request_id) {
            node->right = insert_rec(node->right, req);
        } else {
            node->data = req;
            return node;
        }

        node->height = 1 + max_val(get_height(node->left), get_height(node->right));
        int bal = get_balance(node);

        if (bal > 1 && req.request_id < node->left->data.request_id) {
            return rotate_right(node);
        }
        if (bal < -1 && req.request_id > node->right->data.request_id) {
            return rotate_left(node);
        }
        if (bal > 1 && req.request_id > node->left->data.request_id) {
            node->left = rotate_left(node->left);
            return rotate_right(node);
        }
        if (bal < -1 && req.request_id < node->right->data.request_id) {
            node->right = rotate_right(node->right);
            return rotate_left(node);
        }
        return node;
    }

    avl_node* min_node(avl_node *node) {
        avl_node *curr = node;
        while (curr != nullptr && curr->left != nullptr) {
            curr = curr->left;
        }
        return curr;
    }

    avl_node* delete_rec(avl_node *node, int id) {
        if (node == nullptr) return nullptr;

        if (id < node->data.request_id) {
            node->left = delete_rec(node->left, id);
        } else if (id > node->data.request_id) {
            node->right = delete_rec(node->right, id);
        } else {
            if (node->left == nullptr || node->right == nullptr) {
                avl_node *child = (node->left != nullptr) ? node->left : node->right;
                delete node;
                return child;
            }
            avl_node *succ = min_node(node->right);
            node->data = succ->data;
            node->right = delete_rec(node->right, succ->data.request_id);
        }

        node->height = 1 + max_val(get_height(node->left), get_height(node->right));
        int bal = get_balance(node);

        if (bal > 1 && get_balance(node->left) >= 0) {
            return rotate_right(node);
        }
        if (bal > 1 && get_balance(node->left) < 0) {
            node->left = rotate_left(node->left);
            return rotate_right(node);
        }
        if (bal < -1 && get_balance(node->right) <= 0) {
            return rotate_left(node);
        }
        if (bal < -1 && get_balance(node->right) > 0) {
            node->right = rotate_right(node->right);
            return rotate_left(node);
        }
        return node;
    }

    avl_node* search_rec(avl_node *node, int id, int &steps) {
        if (node == nullptr) return nullptr;
        steps++;
        if (id == node->data.request_id) return node;
        if (id < node->data.request_id) return search_rec(node->left, id, steps);
        return search_rec(node->right, id, steps);
    }

    void in_order_rec(avl_node *node, int &printed, int limit) {
        if (node == nullptr) return;
        in_order_rec(node->left, printed, limit);
        if (limit == 0 || printed < limit) {
            cout << "id: " << node->data.request_id
                 << " | camp: " << node->data.camp_name
                 << " | supply: " << node->data.supply_type
                 << " (" << node->data.supply_weight << " kg)"
                 << " | urgency: " << node->data.urgency
                 << " | pilot: " << node->data.assigned_pilot << "\n";
            printed++;
        }
        in_order_rec(node->right, printed, limit);
    }

    void export_rec(avl_node *node, relief_request out[], int &idx, int max_cap) {
        if (node == nullptr || idx >= max_cap) return;
        export_rec(node->left, out, idx, max_cap);
        if (idx < max_cap) {
            out[idx++] = node->data;
        }
        export_rec(node->right, out, idx, max_cap);
    }

    int count_rec(avl_node *node) {
        if (node == nullptr) return 0;
        return 1 + count_rec(node->left) + count_rec(node->right);
    }

    void free_rec(avl_node *node) {
        if (node == nullptr) return;
        free_rec(node->left);
        free_rec(node->right);
        delete node;
    }

public:
    archive_avl() {
        root = nullptr;
    }

    ~archive_avl() {
        free_rec(root);
    }

    void insert(relief_request req) {
        root = insert_rec(root, req);
    }

    void remove_by_id(int id) {
        root = delete_rec(root, id);
    }

    int total_nodes() {
        return count_rec(root);
    }

    int tree_height() {
        return get_height(root);
    }

    bool search_and_display(int id) {
        int steps = 0;
        avl_node *res = search_rec(root, id, steps);
        if (res == nullptr) {
            cout << "archived mission id " << id << " not found (checked " << steps << " nodes).\n";
            return false;
        }
        cout << "\n--- archived mission found in " << steps << " avl steps ---\n";
        cout << "id: " << res->data.request_id
             << " | camp: " << res->data.camp_name
             << " | supply: " << res->data.supply_type
             << " (" << res->data.supply_weight << " kg)"
             << " | urgency: " << res->data.urgency
             << " | pilot: " << res->data.assigned_pilot << "\n";
        return true;
    }

    void display_sorted(int limit = 20) {
        int total = total_nodes();
        cout << "\n--- completed missions archive (avl tree | nodes: "
             << total << " | height: " << tree_height() << ") ---\n";
        if (root == nullptr) {
            cout << "archive is empty.\n";
            return;
        }
        int printed = 0;
        in_order_rec(root, printed, limit);
        if (limit > 0 && total > limit) {
            cout << "... showing first " << limit << " of " << total << " archived missions.\n";
        }
    }

    int export_to_array(relief_request out[], int start_idx, int max_cap) {
        int idx = start_idx;
        export_rec(root, out, idx, max_cap);
        return idx;
    }

    void compare_with_linked_list(int target_id) {
        int total = total_nodes();
        if (total == 0) {
            cout << "archive is empty.\n";
            return;
        }

        relief_request *temp_arr = new relief_request[total];
        int count = export_to_array(temp_arr, 0, total);

        bench_node *head = nullptr;
        bench_node *tail = nullptr;
        for (int i = 0; i < count; i++) {
            bench_node *n = new bench_node{temp_arr[i], nullptr};
            if (head == nullptr) head = tail = n;
            else {
                tail->next = n;
                tail = n;
            }
        }

        int avl_steps = 0;
        auto t1 = chrono::high_resolution_clock::now();
        avl_node *found_avl = search_rec(root, target_id, avl_steps);
        auto t2 = chrono::high_resolution_clock::now();
        long long avl_ns = chrono::duration_cast<chrono::nanoseconds>(t2 - t1).count();

        int list_steps = 0;
        bool found_list = false;
        auto t3 = chrono::high_resolution_clock::now();
        bench_node *curr = head;
        while (curr != nullptr) {
            list_steps++;
            if (curr->data.request_id == target_id) {
                found_list = true;
                break;
            }
            curr = curr->next;
        }
        auto t4 = chrono::high_resolution_clock::now();
        long long list_ns = chrono::duration_cast<chrono::nanoseconds>(t4 - t3).count();

        cout << "\n--- avl tree vs linked list search comparison ---\n";
        cout << "total archived nodes : " << count << "\n";
        cout << "target request id    : " << target_id << (found_avl != nullptr ? " (found)\n" : " (not found)\n");
        cout << "avl tree height      : " << tree_height() << " (o(log n))\n";
        cout << "avl comparisons      : " << avl_steps << " nodes checked (" << avl_ns << " ns)\n";
        cout << "linked list length   : " << count << " (o(n))\n";
        cout << "linked list steps    : " << list_steps << " nodes checked (" << list_ns << " ns)\n";
        if (found_list && avl_steps > 0) {
            cout << "avl saved            : " << (list_steps - avl_steps) << " comparisons\n";
        }

        while (head != nullptr) {
            bench_node *del = head;
            head = head->next;
            delete del;
        }
        delete[] temp_arr;
    }
};

void merge_requests(relief_request arr[], int left, int mid, int right, int mode) {
    int n1 = mid - left + 1;
    int n2 = right - mid;
    relief_request *l_arr = new relief_request[n1];
    relief_request *r_arr = new relief_request[n2];

    for (int i = 0; i < n1; i++) l_arr[i] = arr[left + i];
    for (int j = 0; j < n2; j++) r_arr[j] = arr[mid + 1 + j];

    int i = 0, j = 0, k = left;
    while (i < n1 && j < n2) {
        bool take_left = false;
        if (mode == 1) {
            take_left = (l_arr[i].camp_name <= r_arr[j].camp_name);
        } else {
            take_left = (l_arr[i].urgency >= r_arr[j].urgency);
        }

        if (take_left) arr[k++] = l_arr[i++];
        else arr[k++] = r_arr[j++];
    }

    while (i < n1) arr[k++] = l_arr[i++];
    while (j < n2) arr[k++] = r_arr[j++];

    delete[] l_arr;
    delete[] r_arr;
}

void merge_sort_requests(relief_request arr[], int left, int right, int mode) {
    if (left >= right) return;
    int mid = left + (right - left) / 2;
    merge_sort_requests(arr, left, mid, mode);
    merge_sort_requests(arr, mid + 1, right, mode);
    merge_requests(arr, left, mid, right, mode);
}

void insertion_sort_by_weight(relief_request arr[], int n) {
    for (int i = 1; i < n; i++) {
        relief_request key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j].supply_weight > key.supply_weight) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}

#endif