
#include <iostream>
#include <string>
using namespace std;
// RepairQueue: a circular queue (FIFO) that holds streetlight poles
// waiting for a technician. Each entry = pole ID + issue description.
// ممتها تسجل طابور الإصلاحات الي لسه متعملتش 
// ترتيب شغل المشروع:
// 1- bstو هيتضاف في linked listهنضيف عمود في 
//2-  و حالته في الليست تتغير تبقي مكسور Queueابلاغ عن العطل في ل
//3-   stackو رقمه و اسم الفني هيتسجلوا في workingو حالته في الليست هتتغير ل queueهيتصلح ف هيطلع من ال 
// linked list --> idاسم العمود- حالته - و 
//queue--> not workingالإصلاحات الي مستنيه بالدور بيخزن العمود ووصف العطل و حالته بتبقي 
//stack--> idسجل الإصلاحات الي حصلت عشان لو فيه مشكلة نتراجع عن الإصلاح بيخزن اسم الفني و 
//bst--> id بيخزن 
class RepairQueue {
public:
    static const int CAPACITY = 100;   // maximum number of waiting poles

private:
    int poleIDs[CAPACITY];  // pole IDs
   //    بتقول ان القيمة ثابتهconst 
// قيمة واحد علي كل الكلاس مش كل اوبجيكت له نسخة من غير الاتنين سوا هيبقي فيه ايرورstatic
    string issues[CAPACITY]; // issue text for each pole (same index as poleIDs)
    int frontIndex;            
    int rearIndex;             
    int itemCount;             // how many items are in the queue now

public:
    // RepairQueue(): constructor
    RepairQueue() {
        frontIndex = -1;
        rearIndex = -1;
        itemCount = 0;
    }

    // isEmpty(): returns true -->فاضية queueلو ال  
    bool isEmpty()  {
        return itemCount == 0;
    }

    // isFull(): returns true  اتملتqueueلو 
    bool isFull()  {
        return itemCount == CAPACITY;
    }

    // size(): return no. of items currently in the queue
    int size()  {
        return itemCount;
    }

    // contains(id) returns true if a pole with this ID is waiting in the queue
    bool contains(int id)  {
        for (int i = 0; i < itemCount; i++) {
            int idx = (frontIndex + i) % CAPACITY;
            if (poleIDs[idx] == id) return true;
        }
        return false;
    }

    //& نص الأصلي بدل ما تعمل نسخة جديدة منه عند استدعائها.
    void enqueue(int id, const string& issue) {
        if (isFull()) {
            cout << "Queue is full"<<endl;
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

    // dequeue():و ترجع الآيديfront بمتسح من ال 
    int dequeue() {
        if (isEmpty()) {
          cout << "Queue is empty"<<endl;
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

    // front() returns the ID of the oldest pole without removing
    int front()  {
        if (isEmpty()) return -1;
        return poleIDs[frontIndex];
    }

    // frontIssue() returns the issue text of the oldest pole
    string frontIssue()  {
        if (isEmpty()) return "";
        return issues[frontIndex];
    }

    // getRear() بترجع أحدث آيدي من غير ما تمسح
    int getRear() {
        if (isEmpty()) return -1;
        return poleIDs[rearIndex];
    }

    // remove(id): deletes every entry with this pole ID from anywhere in the queue
    // The order of the remaining poles stays the same FIFOزي ما هي 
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

    // prints poles from the oldest to the newest
    void display()  {
        if (isEmpty()) {
          cout << "Queue is empty."<<endl;
            return;
        }
          cout << "--- Waiting Lights (FIFO) ---"<<endl;
        for (int i = 0; i < itemCount; i++) {
            int idx = (frontIndex + i) % CAPACITY;
            cout << "Pole #" << poleIDs[idx] << " | Issue: " << issues[idx] <<endl;
        }
    }
};


