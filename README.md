# Disaster Relief Aid & Drone Dispatch System

This is my CS-214 Data Structures and Algorithms semester project in C++. It is a simple console program for handling disaster relief requests, drone dispatch, and route finding between camps.

## Data Structures Used
- Arrays and File Handling: stores staff accounts in users.txt and saves active and past records in text files
- Max Heap: handles urgent SOS requests so higher urgency requests are dispatched first
- Linked List Queue: handles normal supply requests in arrival order
- Circular Array Queue: manages the 5 drone launch pads
- Doubly Linked List: keeps track of drones currently in transit
- Circular Linked List: rotates the on duty drone pilots
- Array Stack and Linked List Stack: supports undoing the last delivery and keeping an activity log
- Hash Table: checks the status of any request quickly using its request id
- AVL Tree: stores past delivered records in sorted order and compares search steps against a linked list
- Merge Sort and Insertion Sort: generates sorted reports by camp name, urgency, or supply weight
- Weighted Graph: finds the shortest distance with Dijkstra and fewest stops with BFS across relief camps

## How to Run
```bash
g++ main.cpp -o relief_app
./relief_app

```

## Default Accounts
- Field Reporter: username `reporter`, password `123`, pin `1111`
- Dispatch Coordinator: username `coord`, password `123`, pin `2222`
- Relief Admin: username `admin`, password `123`, pin `3333`