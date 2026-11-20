// Name: Shaheer Hasan Khan
// Registration No: 543016
// Section: BSCS-15-D
//
// Lab 07, Task 1: Linear queue implemented with a fixed-size array.

#include <iostream>
using namespace std;

class ArrayQueue {
private:
    static const int SIZE = 5;   // capacity is fixed at 5
    int items[SIZE];
    int front;                   // index of the oldest value, -1 when empty
    int rear;                    // index of the newest value, -1 when empty

public:
    ArrayQueue() {
        front = -1;
        rear = -1;
    }

    // Linear queue: full as soon as rear reaches the last slot, even if the
    // slots before front are free. We never shift elements to fix that.
    bool IsFull() {
        return rear == SIZE - 1;
    }

    // Empty whenever front is -1.
    bool IsEmpty() {
        return front == -1;
    }

    // Adds a value at the rear, unless the queue is full.
    void Enqueue(int value) {
        if (IsFull()) {
            cout << "Queue overflow: cannot enqueue " << value << ", the queue is full." << endl;
            return;
        }
        if (IsEmpty()) {
            front = 0;          // first value goes to index 0
        }
        rear++;
        items[rear] = value;
        cout << "Enqueued " << value << endl;
    }

    // Removes the front value and prints it.
    void Dequeue() {
        if (IsEmpty()) {
            cout << "Queue is empty, cannot dequeue." << endl;
            return;
        }
        cout << "Dequeued " << items[front] << endl;
        if (front == rear) {
            // that was the last value, reset so the whole array can be used again
            front = -1;
            rear = -1;
        } else {
            front++;
        }
    }

    // Shows the front value without removing it.
    void Peek() {
        if (IsEmpty()) {
            cout << "Cannot peek, the queue is empty." << endl;
            return;
        }
        cout << "Front element is " << items[front] << endl;
    }

    // Prints the queue from front to rear.
    void Display() {
        if (IsEmpty()) {
            cout << "Queue is empty." << endl;
            return;
        }
        cout << "Queue (front to rear): ";
        for (int i = front; i <= rear; i++) {
            cout << items[i] << " ";
        }
        cout << endl;
    }
};

int main() {
    ArrayQueue q;

    cout << "Fill the queue" << endl;
    q.Enqueue(10);
    q.Enqueue(20);
    q.Enqueue(30);
    q.Enqueue(40);
    q.Enqueue(50);
    q.Display();

    cout << "\nDequeue twice, then try to enqueue 60" << endl;
    q.Dequeue();
    q.Dequeue();
    q.Enqueue(60);          // rejected, rear is still at index 4
    q.Display();
    q.Peek();

    cout << "\nEmpty the queue, then dequeue and peek on empty" << endl;
    while (!q.IsEmpty()) {
        q.Dequeue();
    }
    q.Display();
    q.Dequeue();
    q.Peek();

    cout << "\nEnqueue 70 to check the indices were reset" << endl;
    q.Enqueue(70);
    q.Display();

    return 0;
}