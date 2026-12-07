
#include <iostream>
#include <string>
using namespace std;
// RepairQueue: a circular queue (FIFO) that holds streetlight poles
// waiting for a technician. Each entry = pole ID + issue description.
class RepairQueue {
public:
    static const int CAPACITY = 100;   // maximum number of waiting poles

private:
    int poleIDs[CAPACITY];     // pole IDs
    string issues[CAPACITY]; // issue text for each pole (same index as poleIDs)
    int frontIndex;            // index of the oldest item (-1 if empty)
    int rearIndex;             // index of the newest item (-1 if empty)
    int itemCount;             // how many items are in the queue now

public:
    // RepairQueue(): constructor. Creates an empty queue.
    RepairQueue() {
        frontIndex = -1;
        rearIndex = -1;
        itemCount = 0;
    }

    // isEmpty(): returns true if the queue has no items.
    bool isEmpty() const {
        return itemCount == 0;
    }

    // isFull(): returns true if the queue has reached CAPACITY (100 items).
    bool isFull() const {
        return itemCount == CAPACITY;
    }

    // size(): returns the number of items currently in the queue.
    int size() const {
        return itemCount;
    }

    // contains(id): returns true if a pole with this ID is waiting in the queue.
    bool contains(int id) const {
        for (int i = 0; i < itemCount; i++) {
            int idx = (frontIndex + i) % CAPACITY;
            if (poleIDs[idx] == id) return true;
        }
        return false;
    }

    // enqueue(id, issue): adds a pole at the END of the queue.
    // Prints "Queue is full!" and does nothing if the queue is full.
    void enqueue(int id, const string& issue) {
        if (isFull()) {
            cout << "Queue is full!\n";
            return;
        }
        if (isEmpty()) {
            frontIndex = 0;
            rearIndex = 0;
        } else {
            rearIndex = (rearIndex + 1) % CAPACITY;
        }
        poleIDs[rearIndex] = id;
        issues[rearIndex] = issue;
        itemCount++;
    }

    // dequeue(): removes the pole at the FRONT (oldest) and returns its ID.
    // Prints "Queue is empty!" and returns -1 if the queue is empty.
    int dequeue() {
        if (isEmpty()) {
          cout << "Queue is empty!\n";
            return -1;
        }
        int id = poleIDs[frontIndex];
        itemCount--;
        if (isEmpty()) {
            frontIndex = -1;
            rearIndex = -1;
        } else {
            frontIndex = (frontIndex + 1) % CAPACITY;
        }
        return id;
    }

    // front(): returns the ID of the oldest pole without removing it (-1 if empty).
    int front() const {
        if (isEmpty()) return -1;
        return poleIDs[frontIndex];
    }

    // frontIssue(): returns the issue text of the oldest pole ("" if empty).
    string frontIssue() const {
        if (isEmpty()) return "";
        return issues[frontIndex];
    }

    // getRear(): returns the ID of the newest pole without removing it (-1 if empty).
    int getRear() const {
        if (isEmpty()) return -1;
        return poleIDs[rearIndex];
    }

    // remove(id): deletes every entry with this pole ID from anywhere in the queue.
    // The order of the remaining poles stays the same (FIFO is kept).
    void remove(int id) {
        int n = itemCount;
        for (int i = 0; i < n; i++) {
            string currIssue = issues[frontIndex];
            int currId = dequeue();
            if (currId != id) {
                enqueue(currId, currIssue);
            }
        }
    }

    // display(): prints all poles from the oldest to the newest.
    void display() const {
        if (isEmpty()) {
          cout << "Queue is empty.\n";
            return;
        }
          cout << "--- Waiting Lights (FIFO) ---\n";
        for (int i = 0; i < itemCount; i++) {
            int idx = (frontIndex + i) % CAPACITY;
            cout << "Pole #" << poleIDs[idx] << " | Issue: " << issues[idx] << "\n";
        }
    }
};


