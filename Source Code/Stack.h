#include <iostream>
#include <string>
using namespace std;

class Stack
{
private:
    int poleIDs[100];
    string techNames[100];
    int index;

public:
    Stack()
    {
        index = -1;
    }

    bool IsEmpty()
    {
        return index == -1;
    }

    bool IsFull()
    {
        return index == 99;
    }

    int Size()
    {
        return index + 1;
    }

    void push(int id, string tech)
    {
        if (IsFull())
        {
            cout << "Stack is full!" << endl;
            return;
        }
        index++;
        poleIDs[index] = id;
        techNames[index] = tech;
    }

    int pop()
    {
        if (IsEmpty())
        {
            cout << "Stack is empty!" << endl;
            return -1;
        }
        int Id = poleIDs[index];
        index--;
        return Id;
    }

    int peek()
    {
        if (IsEmpty())
        {
            return -1;
        }
        return poleIDs[index];
    }

    void remove(int id)
    {
        int k = 0;
        for (int i = 0; i <= index; i++)
        {
            if (poleIDs[i] != id)
            {
                poleIDs[k] = poleIDs[i];
                techNames[k] = techNames[i];
                k++;
            }
        }
        index = k - 1;
    }
    void display()
    {
        if (IsEmpty())
        {
            cout << "Stack is empty." << endl;
            return;
        }
        cout << "Stack:" << endl;
        for (int i = index; i >= 0; i--)
        {
            cout << "Pole: " << poleIDs[i] << " | Tech: " << techNames[i] << endl;
        }
    }
};

