#include <iostream>
#include <string>
#include "Streetlight.h"
#include "LinkedList.h"
#include "BST.h"
#include "Queue.h"
#include "stack.h"
using namespace std;

int readint ()      // هتقرأ رقم الاختيار في ال cout
{
    int x;                            
    while (!(cin>>x))
    {
        if (cin.eof())    //end of file يعني الإدخال انتهي 
        return 0;
        cout<<"Wrong Input"<<endl;
        cout<<"Enter input"<<endl;
        cin.clear();       //بتشيل حالة الخطأ من البرنامج بس القيمة الغلط الي دخلت لسه موجودة
        cin.ignore(1000, '\n'); //   دا الي بيشيل القيمة الغلط الي دخلت(\n) يتجاهل لحد 1000 حرف أو نهاية السطر 
        
    }
    return x;
}
string readstring()
{
    string s;                  //getline 
    getline(cin>>ws,s);       // wsبتتجاهل المسافات والأسطر البيضاء الموجودة قبل بداية النص.
    return s;
}
int main()
{
    StreetlightList inventorylist;    //بنخزن فيها الشارع و الآي دي و الحالة
    PoleBST bst;                      //بنعمل سيرش علي الآي دي
    RepairQueue queue;                // البلاغات الي عندنا و المفروض تتصلح و الي عليه الدور
    Stack stack;                // سجل الإصلاحات الي خلصت عشان لو فيه مشكلة نرجعها
    // أمثله 
    inventorylist.insert(1,"Hamza street","Working");
    bst.insert(1);
    inventorylist.insert(2,"Abdel Azim street","working");
    bst.insert(2);
    
    int choice,id;
    string street, issue, tech;
    
    do{
        cout<<"Street light repairdesk program"<<endl;
        cout<<" 1- Add new streetlight (pole)"<<endl; // هنضيف عمود نور 
        cout<<" 2- Delete streeetlight (pole)"<<endl;
        cout<<" 3- Update street name"<<endl;
        cout<<" 4- Display inventory list"<<endl;
        cout<<" 5- Search streetlight (BY bst)"<<endl;
        cout<<" 6- BST Traversal (inorder, preorder, postorder)"<<endl;
        cout<<" 7- Report Broken light (Enqueue)"<<endl;
        cout<<" 8- Repair Next light (Dequeue---> push() to stack)"<<endl;
        cout<<" 9-View Queue and stack "<<endl;
        cout<<" 10- Undo Last Repair (pop ---> Re enqueue)"<<endl;
        cout<<" 11- sort inventory list By Street"<<endl;
        cout<<" 12- Display System Status"<<endl;
        cout<<"0- Exit The program "<<endl;
        cout<<"Enter a number (your choise) "<<endl;
        choice = readint();
         // ملاحظة قبل الشغل في Cases 
         // كل متغير او حاجة بتعملها جوا حالة منهم او جوا شرط منهم مش بتشوف التاني 
         // if منفلصه عن else 
        switch(choice)
        {
            case 1:     // insert in linked list (inventory) and BST و شيكنا لو موجودين قبل كدا ولا لا
            {
                cout<<"Enter Pole id : "<<endl;
                id= readint();
                if (id<=0)
                {
                    cout<<"ID must be greater than 0"<<endl;
                }
                else if(bst.search(id))
                {
                    cout<<"Pole id already exist"<<endl;

                }
                else
                {
                    cout<<"Enter a street name "<<endl;
                    street= readstring();
                    inventorylist.insert(id,street,"Working");
                    bst.insert(id);
                    cout<<"Pole id added successfully -"<<" your id is:"<<id<<endl;
                }
                break;
                
            }
            case 2:
            {
              cout<<"Enter Pole id to delete"<<endl;
              id=readint();
              if(!bst.search(id))
              { cout<< "pole id doasn't exist "<<endl;}
              else 
              {
                inventorylist.remove(id);
                bst.remove(id);
                queue.remove(id);
                stack.remove(id);
                cout<<"pole id: "<<id<<" deleted"<<endl;
              }
              break;
            }
            case 3:
            {
              cout<<"Enter pole id to Update";
              id=readint();
              Streetlight* pole=inventorylist.search(id);
              if (pole==NULL)
              {
                cout<<"Pole not found"<<endl;

              }
              else 
              {
                cout<<"Enter New street Name"<<endl;
                pole->street= readstring();  //we access street Variable in the linked list not the main (مش الي عملناه من شوية)
                cout<<"Street updated successfully"<<endl;

              }
              break;

            }
            case 4:
            {
               inventorylist.display(); break;
            }
            case 5:
            {
                cout<<"Enter pole id to search: ";
                id=readint();
                if (bst.search(id))
                {
                    Streetlight* pole =inventorylist.search(id);
                    cout<<" found in the BST : "<<pole->id<<endl;
                    cout<<"Street :"<<pole->street<<endl;
                    cout<<"Status :"<<pole->status<<endl;
                }
                else
                {
                    cout<<"pole not found in the BST"<<endl;
                }
                break;
            }
            case 6:
            {
                cout<<" inorder: "<<endl; bst.inorder();
                cout<<"preorder: "; bst.preorder();
                cout<<"postorder: "<<endl; bst.postorder();
                break;
            }
            case 7:
            {
                cout<<"Enter Broken Pole id: ";
                id=readint();
                Streetlight *pole= inventorylist.search(id);
                if(pole== NULL)
                {
                    cout<<"Pole not found"<<endl;
                }
                else if(queue.contains(id))
                {
                    cout<<"pole is already in the repair queue"<<endl;
                }
                else if(queue.isFull())
                { cout<<"queue is full"<<endl;}
                else
                {
                    cout<<"Enter fault issue: "<<endl;
                    issue=readstring();
                    pole->status= "Broken";
                    queue.enqueue(id,issue);
                    cout<<"pole :"<<id<<"added tp repair queue"<<endl;
                }
                break;
            }
            case 8:
            {
              if(queue.isEmpty())  // هل فيه بلاغات أصلا؟
              {
                cout<<"No broken lights in queue"<<endl;
              }
              else if(stack.IsFull())   //هل عندنا اماكن للشغل؟
              {cout<<"Repair stack is full"<<endl;}
              else
              {
                int nextpole= queue.front();
                cout<<"Reparing pole "<<nextpole<<endl;
                cout<<"enter tech name"<<endl;
                tech=readstring();
                id=queue.dequeue();      // شيلنا الي عملناه
                Streetlight* pole = inventorylist.search(id);
                if(pole!= NULL)
                {   
                    pole->status="Working";
                }
                stack.push(id,tech);   // حطينا الي عملناه هنا أكنها سجل او history
                cout<<"pole :"<<id<<"repaired and saved to stack"<<endl; 
                 
              }
              break;
            }
            case 9:
            {
                queue.display();
                cout<<endl;
                stack.display();
                break;
            }
            case 10:
            {   
              if(stack.IsEmpty())
              {
                cout<<"No recent repairs to undo "<<endl;
              }
              else
              {
                id=stack.peek();
                Streetlight* pole = inventorylist.search(id);
                
              
              if (pole == NULL)
              {
                stack.pop();
                cout<<"Cannot undo:pole id: "<<id<<"was deleted from inventory list"<<endl;
              }
              else if (queue.contains(id))
              {
                stack.pop();
                pole->status= "Broken";
                cout<<"pole id : "<<id<<"is already in the repair queue (duplicate avoided)"<<endl;
              }
              else if (queue.isFull())
              {
                cout<<"queue is full, repair in stack"<<endl;
              }
              else
              {
                stack.pop();
                pole->status= "Broken";
                queue.enqueue(id,"Reopened Repair");
                cout<<"Undo completed for pole id: "<<id<<"now it's Broken and returned to queue"<<endl;
              }
             }
             break;
            }
            case 11:
            {
                inventorylist.sortByStreet();
                break;
            }
            case 12:
            {
                cout<<"  Program Status"<<endl;
                cout<<" inventory poles: "<<inventorylist.count()<<endl;
                cout<<" BST id's index"<<bst.count()<<endl;
                cout<<" size of queue (wating poles to repair) "<<queue.size()<<endl;
                cout<<" Repairs in stack ( finished pole) : "<<stack.Size()<<endl;
                break;
            }
            case 0:
            {
                cout<<"  exit  "<<endl; break;
            }
            default:
            cout<<"invalid choise of cases"<<endl;
        }
  
        
    }
while (choice!= 0);
return 0;
}

