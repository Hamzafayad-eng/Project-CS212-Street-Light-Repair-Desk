# CS212 Data Structures Project
## Streetlight Repair Desk (Project 77)

Console app in C++ to manage streetlights and repair requests using manual data structures (without STL)

### Team Members (CRN 7180 ,7182 - Team 77)
- Mohamed Ahmed Abdelkhalek Gohary - 200038102
- Yusuf Ahmed Muhammad Sayed - 200067726
- Bilal Mahmoud Fahmy Mahmoud - 200069114
- Abdelrahman Salah Ibrahim Abdelwahab - 200070046
- Abdul-Azim Ibrahim Abdul-Azim Ibrahim Jabr - 200073612
- Hamza Abdelfattah Elazab Fayad - 200083256

### Data Structures
- Linked List (LinkedList.h): stores all streetlights (id, street, status) + Bubble Sort by street
- BST (BST.h): search pole by id + insert, delete, inorder, preorder, postorder
- Queue (Queue.h): circular array queue (FIFO) for broken poles waiting for repair
- Stack (Stack.h): array stack (LIFO) for recent repairs and undo last repair

### Folders
- Report: project documentation
- Screenshots: program run screenshots
- Source Code: main.cpp, LinkedList.h, BST.h, Queue.h, Stack.h
- test: test cases and Big-O analysis
  
### Setup Requirements:

A C++ compiler that supports C++11
Visual Studio Code
The C/C++ extension Microsoft installed in VS Code
No external libraries are needed. The project uses only the C++ standard
### How to Run

Using Visual Studio Code:
1. Download or clone the repo
2. Open Visual Studio and add all files inside Source Code
3. Press Ctrl + F5 to build and run

Using PowerShell (g++):
cd "Source Code"
g++ -std=c++11 main.cpp -o app.exe
.\app.exe

### Menu Options
1. Add new streetlight
2. Delete streetlight
3. Update street name
4. Display inventory list
5. Search streetlight (BST)
6. BST Traversal
7. Report broken light (Enqueue)
8. Repair next light (Dequeue + Push)
9. View Queue and Stack
10. Undo last repair (Pop + Re-enqueue)
11. Sort inventory by street
12. Display system status
0. Exit
