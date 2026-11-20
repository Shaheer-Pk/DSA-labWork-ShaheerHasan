// Name: Shaheer Hasan Khan
// Registration No: 543016
// Section: BSCS-15-D
//
// Lab 07, Task 6: Deque implemented with doubly linked nodes,
// with a repeating menu at the end of main.

#include <iostream>
using namespace std;

class LinkedDeque {
private:
    struct node {
        int data;
        node* next;
        node* prev;
    };

    node* front;    // first node, front->prev is always nullptr
    node* rear;     // last node, rear->next is always nullptr

public:
    LinkedDeque() {
        front = nullptr;
        rear = nullptr;
    }

    bool IsEmpty() {
        return front == nullptr;
    }

    // New node becomes the front, no traversal needed.
    void InsertFront(int value) {
        node* n = new node;
        n->data = value;
        n->prev = nullptr;
        n->next = front;

        if (IsEmpty()) {
            rear = n;               // only node, so it is also the rear
        } else {
            front->prev = n;        // old front points back to the new node
        }
        front = n;
        cout << "Inserted " << value << " at front" << endl;
    }

    // New node becomes the rear, no traversal needed.
    void InsertRear(int value) {
        node* n = new node;
        n->data = value;
        n->next = nullptr;
        n->prev = rear;

        if (IsEmpty()) {
            front = n;
        } else {
            rear->next = n;         // old rear points forward to the new node
        }
        rear = n;
        cout << "Inserted " << value << " at rear" << endl;
    }

    // Removes the front node, prints its value and frees it.
    void DeleteFront() {
        if (IsEmpty()) {
            cout << "Deque is empty, cannot delete from front." << endl;
            return;
        }
        node* old = front;
        cout << "Deleted " << old->data << " from front" << endl;
        front = front->next;
        if (front == nullptr) {
            rear = nullptr;         // removed the only node
        } else {
            front->prev = nullptr;  // new front has nothing before it
        }
        delete old;
    }

    // Removes the rear node, prints its value and frees it.
    void DeleteRear() {
        if (IsEmpty()) {
            cout << "Deque is empty, cannot delete from rear." << endl;
            return;
        }
        node* old = rear;
        cout << "Deleted " << old->data << " from rear" << endl;
        rear = rear->prev;
        if (rear == nullptr) {
            front = nullptr;        // removed the only node
        } else {
            rear->next = nullptr;   // new rear has nothing after it
        }
        delete old;
    }

    // Prints the deque from front to rear.
    void Display() {
        if (IsEmpty()) {
            cout << "Deque is empty." << endl;
            return;
        }
        cout << "Deque (front to rear): ";
        node* cur = front;
        while (cur != nullptr) {
            cout << cur->data << " ";
            cur = cur->next;
        }
        cout << endl;
    }

    // Deletes every remaining node and puts the deque back to empty.
    void ClearDeque() {
        int count = 0;
        while (front != nullptr) {
            node* old = front;
            front = front->next;
            delete old;
            count++;
        }
        rear = nullptr;
        if (count > 0) {
            cout << "Released " << count << " remaining node(s)." << endl;
        }
    }
};

int main() {
    cout << "Build from empty: 20 at rear, 10 at front, 30 at rear" << endl;
    LinkedDeque d;
    d.InsertRear(20);
    d.InsertFront(10);
    d.InsertRear(30);
    d.Display();

    cout << "\nDelete from front and rear" << endl;
    d.DeleteFront();
    d.DeleteRear();
    d.Display();

    cout << "\nDelete the remaining node, then insert again" << endl;
    d.DeleteFront();
    d.Display();
    d.DeleteRear();         // empty deque, should just print a message
    d.InsertRear(40);
    d.InsertFront(35);
    d.Display();

    cout << "\nOnly node removed from the opposite end" << endl;
    LinkedDeque single;
    single.InsertFront(50);
    single.DeleteRear();
    single.Display();
    single.InsertRear(60);
    single.DeleteFront();
    single.Display();

    cout << "\nExit with nodes still in the deque" << endl;
    d.ClearDeque();
    d.Display();

    // Interactive menu, runs until the user picks Exit.
    cout << "\nMenu mode" << endl;
    LinkedDeque menuDeque;
    int choice = 0;
    int value = 0;

    do {
        cout << "\n1. Insert front" << endl;
        cout << "2. Insert rear" << endl;
        cout << "3. Delete front" << endl;
        cout << "4. Delete rear" << endl;
        cout << "5. Display" << endl;
        cout << "6. Exit" << endl;
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                cout << "Enter value: ";
                cin >> value;
                menuDeque.InsertFront(value);
                break;
            case 2:
                cout << "Enter value: ";
                cin >> value;
                menuDeque.InsertRear(value);
                break;
            case 3:
                menuDeque.DeleteFront();
                break;
            case 4:
                menuDeque.DeleteRear();
                break;
            case 5:
                menuDeque.Display();
                break;
            case 6:
                cout << "Exiting." << endl;
                break;
            default:
                cout << "Invalid choice, please enter a number from 1 to 6." << endl;
        }
    } while (choice != 6);

    menuDeque.ClearDeque();     // free whatever is left before exiting

    return 0;
}