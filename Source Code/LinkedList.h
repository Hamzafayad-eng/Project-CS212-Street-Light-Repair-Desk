#include <iostream>
#include <string>
using namespace std;

struct Streetlight {
    int id;
    string street;
    string status;

    Streetlight() {
        id = 0;
        street = "";
        status = "Working";
    }

    Streetlight(int i, string st, string stat) {
        id = i;
        street = st;
        status = stat;
    }
};

struct ListNode {
    Streetlight data;
    ListNode* next;

    ListNode(Streetlight light) {
        data = light;
        next = NULL;
    }
};

class StreetlightList {
private:
    ListNode* head;

public:
    StreetlightList() {
        head = NULL;
    }

    ~StreetlightList() {
        ListNode* curr = head;
        while (curr != NULL) {
            ListNode* nxt = curr->next;
            delete curr;
            curr = nxt;
        }
        head = NULL;
    }

    bool isEmpty() {
        return head == NULL;
    }

    void insert(int id, string street, string status) {
        Streetlight light(id, street, status);
        ListNode* newNode = new ListNode(light);

        if (head == NULL) {
            head = newNode;
            return;
        }
        ListNode* temp = head;
        while (temp->next != NULL) {
            temp = temp->next;
        }
        temp->next = newNode;
    }

    Streetlight* search(int id) {
        ListNode* temp = head;
        while (temp != NULL) {
            if (temp->data.id == id) {
                return &(temp->data);
            }
            temp = temp->next;
        }
        return NULL;
    }

    void remove(int id) {
        if (head == NULL) return;

        ListNode* temp = head;
        ListNode* prev = NULL;

        if (temp != NULL && temp->data.id == id) {
            head = temp->next;
            delete temp;
            return;
        }

        while (temp != NULL && temp->data.id != id) {
            prev = temp;
            temp = temp->next;
        }

        if (temp == NULL) return;

        prev->next = temp->next;
        delete temp;
    }

    int count() {
        int c = 0;
        ListNode* temp = head;
        while (temp != NULL) {
            c++;
            temp = temp->next;
        }
        return c;
    }

    void display() {
        if (head == NULL) {
            cout << "Inventory is empty" << endl;
            return;
        }
        cout << "Streetlight Inventory (" << count() << " poles):" << endl;
        ListNode* temp = head;
        while (temp != NULL) {
            cout << "ID: " << temp->data.id
                 << " | Street: " << temp->data.street
                 << " | Status: " << temp->data.status << endl;
            temp = temp->next;
        }
    }

    void sortByStreet() {
        if (head == NULL || head->next == NULL) {
            cout << "Nothing to sort" << endl;
            return;
        }

        bool swapped;
        do {
            swapped = false;
            ListNode* curr = head;
            while (curr->next != NULL) {
                if (curr->data.street > curr->next->data.street) {
                    Streetlight temp = curr->data;
                    curr->data = curr->next->data;
                    curr->next->data = temp;
                    swapped = true;
                }
                curr = curr->next;
            }
        } while (swapped);

        cout << "Inventory sorted by street name" << endl;
        display();
    }
};
