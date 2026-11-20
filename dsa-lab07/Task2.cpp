// Name: Shaheer Hasan Khan
// Registration No: 543016
// Section: BSCS-15-D
//
// Lab 07, Task 2: Queue implemented with singly linked nodes.

#include <iostream>
using namespace std;

class LinkedQueue {
private:
    struct node {
        int data;
        node* next;
    };

    node* front;    // oldest node, removal happens here
    node* rear;     // newest node, insertion happens here

public:
    LinkedQueue() {
        front = nullptr;
        rear = nullptr;
    }

    bool IsEmpty() {
        return front == nullptr;
    }

    // Adds a new node at the rear without walking the list.
    void Enqueue(int value) {
        node* n = new node;
        n->data = value;
        n->next = nullptr;

        if (IsEmpty()) {
            front = n;      // first node is both front and rear
            rear = n;
        } else {
            rear->next = n;
            rear = n;
        }
        cout << "Enqueued " << value << endl;
    }

    // Removes the front node, prints its value and frees it.
    void Dequeue() {
        if (IsEmpty()) {
            cout << "Queue is empty, cannot dequeue." << endl;
            return;
        }
        node* old = front;
        cout << "Dequeued " << old->data << endl;
        front = front->next;
        if (front == nullptr) {
            rear = nullptr;     // removed the last node, rear must not dangle
        }
        delete old;
    }

    // Shows the front value without removing it.
    void Peek() {
        if (IsEmpty()) {
            cout << "Cannot peek, the queue is empty." << endl;
            return;
        }
        cout << "Front element is " << front->data << endl;
    }

    // Prints the queue from front to rear.
    void Display() {
        if (IsEmpty()) {
            cout << "Queue is empty." << endl;
            return;
        }
        cout << "Queue (front to rear): ";
        node* cur = front;
        while (cur != nullptr) {
            cout << cur->data << " ";
            cur = cur->next;
        }
        cout << endl;
    }

    // Deletes every remaining node and puts the queue back to empty.
    void ClearQueue() {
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
        else {
            cout << "Nothing to release (queue was empty)" << endl;
        }
    }
};

int main() {
    LinkedQueue q;

    cout << "Basic operations" << endl;
    q.Enqueue(10);
    q.Enqueue(20);
    q.Enqueue(30);
    q.Dequeue();
    q.Display();
    q.Peek();

    cout << "\nRemove the remaining nodes, including the only node" << endl;
    q.Dequeue();
    q.Dequeue();            // this one removes the only node left
    q.Display();

    cout << "\nDequeue and peek on an empty queue" << endl;
    q.Dequeue();
    q.Peek();

    cout << "\nInsert after the queue became empty" << endl;
    q.Enqueue(40);
    q.Display();
    q.Dequeue();            // only node again, then reuse the queue
    q.Enqueue(50);
    q.Enqueue(60);
    q.Enqueue(70);
    q.Display();

    cout << "\nExit with nodes still in the queue" << endl;
    q.ClearQueue();
    q.Display();

    return 0;
}