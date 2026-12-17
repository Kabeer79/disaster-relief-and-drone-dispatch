#include <iostream>
#include <fstream>
#include <string>
#include "models.h"
#include "queues_heap.h"
#include "lists.h"
#include "stacks_hash.h"
#include "tree_sort.h"
#include "relief_map.h"
using namespace std;

auth_system auth("users.txt");
sos_heap er_heap;
supply_queue std_q;
pad_queue pad_q;
active_list in_transit;
pilot_rotation pilots;
undo_stack u_stack;
activity_stack a_log;
status_map s_map;
archive_avl archive;
relief_map d_map;

void save_active_missions() {
    relief_request buf[500];
    int n = 0;
    n = er_heap.export_to_array(buf, n, 500);
    n = std_q.export_to_array(buf, n, 500);
    n = in_transit.export_to_array(buf, n, 500);

    ofstream fout("missions_active.txt");
    for (int i = 0; i < n; i++) {
        fout << buf[i].request_id << " "
             << buf[i].camp_name << " "
             << buf[i].supply_type << " "
             << buf[i].supply_weight << " "
             << buf[i].urgency << " "
             << buf[i].status << " "
             << buf[i].assigned_pilot << "\n";
    }
    fout.close();
}

void save_archive_missions() {
    relief_request buf[500];
    int n = archive.export_to_array(buf, 0, 500);

    ofstream fout("missions_archive.txt");
    for (int i = 0; i < n; i++) {
        fout << buf[i].request_id << " "
             << buf[i].camp_name << " "
             << buf[i].supply_type << " "
             << buf[i].supply_weight << " "
             << buf[i].urgency << " "
             << buf[i].status << " "
             << buf[i].assigned_pilot << "\n";
    }
    fout.close();
}

void seed_active_missions() {
    relief_request r1 = {2001, "camp_alpha", "medical_kit", 12.5, 10, "queued", "unassigned"};
    relief_request r2 = {2002, "camp_echo", "oxygen_pack", 18.0, 8, "queued", "unassigned"};
    relief_request r3 = {2003, "camp_bravo", "food_packs", 25.0, 4, "queued", "unassigned"};
    relief_request r4 = {2004, "camp_delta", "clean_water", 30.0, 3, "queued", "unassigned"};
    relief_request r5 = {2005, "camp_hotel", "trauma_kit", 9.5, 9, "in_transit", "pilot_alpha"};
    relief_request r6 = {2006, "camp_kilo", "blankets", 22.0, 5, "in_transit", "pilot_bravo"};

    er_heap.insert(r1);
    pad_q.enqueue(r1);
    er_heap.insert(r2);
    std_q.enqueue(r3);
    std_q.enqueue(r4);
    in_transit.insert_end(r5);
    in_transit.insert_end(r6);

    relief_request init_list[6] = {r1, r2, r3, r4, r5, r6};
    for (int i = 0; i < 6; i++) {
        s_map.put(init_list[i].request_id, init_list[i].camp_name, init_list[i].supply_type, init_list[i].status);
    }
    save_active_missions();
}

void seed_archive_missions() {
    string camps[11] = {
        "camp_alpha", "camp_bravo", "camp_charlie", "camp_delta",
        "camp_echo", "camp_foxtrot", "camp_golf", "camp_hotel",
        "camp_india", "camp_juliet", "camp_kilo"
    };
    string supplies[5] = {
        "medical_kit", "food_packs", "clean_water", "tents", "blankets"
    };
    string p_names[4] = {
        "pilot_alpha", "pilot_bravo", "pilot_charlie", "pilot_delta"
    };

    for (int i = 0; i < 100; i++) {
        relief_request r;
        r.request_id = 1001 + i;
        r.camp_name = camps[i % 11];
        r.supply_type = supplies[i % 5];
        r.supply_weight = 5.0 + (i % 25);
        r.urgency = 1 + (i % 10);
        r.status = "delivered";
        r.assigned_pilot = p_names[i % 4];
        archive.insert(r);
        s_map.put(r.request_id, r.camp_name, r.supply_type, r.status);
    }
    save_archive_missions();
}

void load_all_data() {
    ifstream fin_act("missions_active.txt");
    int act_count = 0;
    if (fin_act.is_open()) {
        relief_request r;
        while (fin_act >> r.request_id >> r.camp_name >> r.supply_type
                       >> r.supply_weight >> r.urgency >> r.status >> r.assigned_pilot) {
            if (r.status == "in_transit") {
                in_transit.insert_end(r);
            } else if (r.urgency >= 6) {
                er_heap.insert(r);
            } else {
                std_q.enqueue(r);
            }
            s_map.put(r.request_id, r.camp_name, r.supply_type, r.status);
            act_count++;
        }
        fin_act.close();
    }
    if (act_count == 0) {
        seed_active_missions();
    }

    ifstream fin_arc("missions_archive.txt");
    int arc_count = 0;
    if (fin_arc.is_open()) {
        relief_request r;
        while (fin_arc >> r.request_id >> r.camp_name >> r.supply_type
                       >> r.supply_weight >> r.urgency >> r.status >> r.assigned_pilot) {
            archive.insert(r);
            s_map.put(r.request_id, r.camp_name, r.supply_type, r.status);
            arc_count++;
        }
        fin_arc.close();
    }
    if (arc_count == 0) {
        seed_archive_missions();
    }
}

void log_new_request() {
    relief_request r;
    int rapid = 0;

    cout << "\n--- log sos / supply request ---\n";
    cout << "request id (e.g. 2010): ";
    cin >> r.request_id;
    cout << "camp name (no spaces, e.g. camp_alpha): ";
    cin >> r.camp_name;
    cout << "supply type (no spaces, e.g. medical_kit): ";
    cin >> r.supply_type;
    cout << "supply weight (kg): ";
    cin >> r.supply_weight;
    cout << "urgency level (1-5 standard, 6-10 critical sos): ";
    cin >> r.urgency;

    if (r.urgency < 1) r.urgency = 1;
    if (r.urgency > 10) r.urgency = 10;

    r.status = "queued";
    r.assigned_pilot = "unassigned";

    if (r.urgency >= 6) {
        cout << "rapid air-drop launch pad needed? (1=yes, 0=no): ";
        cin >> rapid;
        if (rapid == 1) {
            pad_q.enqueue(r);
        }
        er_heap.insert(r);
        cout << "critical sos request added to emergency max-heap.\n";
    } else {
        std_q.enqueue(r);
        cout << "standard request added to supply linked-list queue.\n";
    }

    s_map.put(r.request_id, r.camp_name, r.supply_type, r.status);
    a_log.push("logged request " + to_string(r.request_id) + " for " + r.camp_name);
    save_active_missions();
}

void dispatch_next_mission() {
    relief_request next_req;
    bool got_one = false;

    if (!er_heap.is_empty()) {
        got_one = er_heap.extract_max(next_req);
        if (!pad_q.is_empty()) {
            relief_request pad_cleared;
            pad_q.dequeue(pad_cleared);
        }
    } else if (!std_q.is_empty()) {
        got_one = std_q.dequeue(next_req);
    }

    if (!got_one) {
        cout << "no waiting requests to dispatch.\n";
        return;
    }

    next_req.assigned_pilot = pilots.get_next_pilot();
    next_req.status = "in_transit";
    in_transit.insert_end(next_req);
    s_map.update_status(next_req.request_id, "in_transit");
    a_log.push("dispatched request " + to_string(next_req.request_id) + " with " + next_req.assigned_pilot);
    save_active_missions();

    cout << "\n--- drone mission dispatched ---\n";
    cout << "id: " << next_req.request_id
         << " | camp: " << next_req.camp_name
         << " | supply: " << next_req.supply_type
         << " | urgency: " << next_req.urgency
         << " | pilot: " << next_req.assigned_pilot << "\n";
}

void complete_mission() {
    int id;
    cout << "\nenter active mission id to mark delivered: ";
    cin >> id;

    relief_request done;
    if (!in_transit.remove_by_id(id, done)) {
        cout << "active mission id " << id << " not found.\n";
        return;
    }

    done.status = "delivered";
    archive.insert(done);
    u_stack.push(done);
    s_map.update_status(done.request_id, "delivered");
    a_log.push("completed mission " + to_string(done.request_id) + " at " + done.camp_name);
    save_active_missions();
    save_archive_missions();

    cout << "mission " << done.request_id << " delivered and archived in avl tree.\n";
}

void undo_last_completion() {
    relief_request prev_req;
    if (!u_stack.pop(prev_req)) {
        cout << "no recent completion to undo.\n";
        return;
    }

    archive.remove_by_id(prev_req.request_id);
    prev_req.status = "in_transit";
    in_transit.insert_end(prev_req);
    s_map.update_status(prev_req.request_id, "in_transit");
    a_log.push("undid completion for mission " + to_string(prev_req.request_id));
    save_active_missions();
    save_archive_missions();

    cout << "undo successful: mission " << prev_req.request_id << " restored to in_transit.\n";
}

void lookup_status() {
    int id;
    cout << "\nenter request id to lookup: ";
    cin >> id;
    s_map.lookup(id);
}

void archive_menu() {
    int ch = 0;
    cout << "\n--- completed missions archive (avl tree) ---\n";
    cout << "1. view sorted archive (in-order traversal)\n";
    cout << "2. search archived mission by id\n";
    cout << "3. compare avl tree vs linked list search speed\n";
    cout << "choice: ";
    cin >> ch;

    if (ch == 1) {
        archive.display_sorted(20);
    } else if (ch == 2) {
        int id;
        cout << "enter archived id (e.g. 1050): ";
        cin >> id;
        archive.search_and_display(id);
    } else if (ch == 3) {
        int id;
        cout << "enter target id to test (e.g. 1099): ";
        cin >> id;
        archive.compare_with_linked_list(id);
    } else {
        cout << "invalid choice.\n";
    }
}

void reports_menu() {
    int ch = 0;
    cout << "\n--- sorted relief reports ---\n";
    cout << "1. sort all missions by camp name (merge sort)\n";
    cout << "2. sort all missions by urgency (merge sort)\n";
    cout << "3. sort active/queued missions by supply weight (insertion sort)\n";
    cout << "choice: ";
    cin >> ch;

    relief_request buf[500];
    int n = 0;

    if (ch == 1 || ch == 2) {
        n = er_heap.export_to_array(buf, n, 500);
        n = std_q.export_to_array(buf, n, 500);
        n = in_transit.export_to_array(buf, n, 500);
        n = archive.export_to_array(buf, n, 500);
        if (n == 0) {
            cout << "no missions available.\n";
            return;
        }
        merge_sort_requests(buf, 0, n - 1, ch);
    } else if (ch == 3) {
        n = er_heap.export_to_array(buf, n, 500);
        n = std_q.export_to_array(buf, n, 500);
        n = in_transit.export_to_array(buf, n, 500);
        if (n == 0) {
            cout << "no active missions available.\n";
            return;
        }
        insertion_sort_by_weight(buf, n);
    } else {
        cout << "invalid choice.\n";
        return;
    }

    int show = (n < 20) ? n : 20;
    cout << "\n--- sorted report (showing " << show << " of " << n << ") ---\n";
    for (int i = 0; i < show; i++) {
        cout << "id: " << buf[i].request_id
             << " | camp: " << buf[i].camp_name
             << " | supply: " << buf[i].supply_type
             << " | weight: " << buf[i].supply_weight << " kg"
             << " | urgency: " << buf[i].urgency
             << " | status: " << buf[i].status << "\n";
    }
}

void route_finder_menu(bool allow_edit) {
    int ch = 0;
    cout << "\n--- disaster zone route finder (12-node graph) ---\n";
    cout << "1. view locations and flight corridors\n";
    cout << "2. shortest distance route (dijkstra)\n";
    cout << "3. fewest stops route (bfs)\n";
    if (allow_edit) {
        cout << "4. add or update corridor distance\n";
    }
    cout << "choice: ";
    cin >> ch;

    if (ch == 1) {
        d_map.display_locations();
        d_map.display_routes();
    } else if (ch == 2) {
        int s, d;
        d_map.display_locations();
        cout << "start index (0-11): ";
        cin >> s;
        cout << "destination index (0-11): ";
        cin >> d;
        d_map.shortest_path_dijkstra(s, d);
    } else if (ch == 3) {
        int s, d;
        d_map.display_locations();
        cout << "start index (0-11): ";
        cin >> s;
        cout << "destination index (0-11): ";
        cin >> d;
        d_map.fewest_stops_bfs(s, d);
    } else if (allow_edit && ch == 4) {
        int u, v, w;
        d_map.display_locations();
        cout << "enter location 1 index (0-11): ";
        cin >> u;
        cout << "enter location 2 index (0-11): ";
        cin >> v;
        cout << "enter new distance (km): ";
        cin >> w;
        d_map.add_route(u, v, w);
        cout << "flight corridor updated.\n";
    } else {
        cout << "invalid choice.\n";
    }
}

void delete_invalid_request() {
    int id;
    cout << "\nenter request id to delete: ";
    cin >> id;

    bool found = false;
    relief_request dummy;
    if (er_heap.remove_by_id(id)) found = true;
    if (std_q.remove_by_id(id)) found = true;
    if (in_transit.remove_by_id(id, dummy)) found = true;

    archive.remove_by_id(id);
    s_map.remove_key(id);
    save_active_missions();
    save_archive_missions();

    if (found) {
        cout << "active/queued request " << id << " deleted.\n";
    } else {
        cout << "removed id " << id << " from archive and status table if present.\n";
    }
}

void reporter_menu(string uname) {
    int ch = 0;
    while (true) {
        cout << "\n=============================================\n";
        cout << " field reporter menu (" << uname << ")\n";
        cout << "=============================================\n";
        cout << "1. log new sos / supply request\n";
        cout << "2. view waiting queues and launch pads\n";
        cout << "3. instant request status lookup\n";
        cout << "4. disaster zone route finder\n";
        cout << "5. logout\n";
        cout << "choice: ";
        cin >> ch;

        if (ch == 1) log_new_request();
        else if (ch == 2) {
            er_heap.display();
            std_q.display();
            pad_q.display();
        }
        else if (ch == 3) lookup_status();
        else if (ch == 4) route_finder_menu(false);
        else if (ch == 5) break;
        else cout << "invalid choice.\n";
    }
}

void coordinator_menu(string uname) {
    int ch = 0;
    while (true) {
        cout << "\n=============================================\n";
        cout << " dispatch coordinator menu (" << uname << ")\n";
        cout << "=============================================\n";
        cout << "1. dispatch next priority drone mission\n";
        cout << "2. view active in-transit missions (forward)\n";
        cout << "3. view active in-transit missions (backward)\n";
        cout << "4. view on-duty pilot shift rotation\n";
        cout << "5. mark active mission delivered\n";
        cout << "6. undo last mission completion\n";
        cout << "7. view dispatch activity log\n";
        cout << "8. completed missions archive & avl benchmark\n";
        cout << "9. instant request status lookup\n";
        cout << "10. logout\n";
        cout << "choice: ";
        cin >> ch;

        if (ch == 1) dispatch_next_mission();
        else if (ch == 2) in_transit.display_forward();
        else if (ch == 3) in_transit.display_backward();
        else if (ch == 4) pilots.display_pilots();
        else if (ch == 5) complete_mission();
        else if (ch == 6) undo_last_completion();
        else if (ch == 7) a_log.display();
        else if (ch == 8) archive_menu();
        else if (ch == 9) lookup_status();
        else if (ch == 10) break;
        else cout << "invalid choice.\n";
    }
}

void admin_menu(string uname) {
    int ch = 0;
    while (true) {
        cout << "\n=============================================\n";
        cout << " relief admin menu (" << uname << ")\n";
        cout << "=============================================\n";
        cout << "1. view all staff accounts\n";
        cout << "2. delete a staff account\n";
        cout << "3. view all queues and active missions\n";
        cout << "4. completed missions archive & avl benchmark\n";
        cout << "5. delete invalid request by id\n";
        cout << "6. generate sorted relief reports\n";
        cout << "7. manage disaster zone map & routes\n";
        cout << "8. instant request status lookup\n";
        cout << "9. logout\n";
        cout << "choice: ";
        cin >> ch;

        if (ch == 1) auth.view_all_staff();
        else if (ch == 2) auth.delete_staff();
        else if (ch == 3) {
            er_heap.display();
            std_q.display();
            pad_q.display();
            in_transit.display_forward();
        }
        else if (ch == 4) archive_menu();
        else if (ch == 5) delete_invalid_request();
        else if (ch == 6) reports_menu();
        else if (ch == 7) route_finder_menu(true);
        else if (ch == 8) lookup_status();
        else if (ch == 9) break;
        else cout << "invalid choice.\n";
    }
}

int main() {
    load_all_data();
    int choice = 0;

    while (true) {
        cout << "\n=============================================\n";
        cout << " disaster relief aid & drone dispatch system\n";
        cout << "=============================================\n";
        cout << "1. staff login\n";
        cout << "2. register new staff account\n";
        cout << "3. forgot / recover password\n";
        cout << "4. exit\n";
        cout << "choice: ";
        cin >> choice;

        if (choice == 1) {
            string role, uname;
            if (auth.login_user(role, uname)) {
                if (role == "reporter") reporter_menu(uname);
                else if (role == "coordinator") coordinator_menu(uname);
                else if (role == "admin") admin_menu(uname);
            }
        } else if (choice == 2) {
            auth.register_user();
        } else if (choice == 3) {
            auth.recover_password();
        } else if (choice == 4) {
            save_active_missions();
            save_archive_missions();
            cout << "all data saved. exiting system.\n";
            break;
        } else {
            cout << "invalid choice.\n";
        }
    }
    return 0;
}