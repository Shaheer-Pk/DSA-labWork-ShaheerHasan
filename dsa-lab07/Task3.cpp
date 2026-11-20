// Name: Shaheer Hasan Khan
// Registration No: 543016
// Section: BSCS-15-D
//
// Lab 07, Task 3: Circular queue implemented with a fixed-size array.

#include <iostream>
using namespace std;

class CircularQueue {
private:
    static const int SIZE = 5;   // capacity is fixed at 5
    int items[SIZE];
    int front;                   // index of the oldest value, -1 when empty
    int rear;                    // index of the newest value, -1 when empty

public:
    CircularQueue() {
        front = -1;
        rear = -1;
    }

    // Full when the next slot after rear is where front is.
    bool IsFull() {
        return (rear + 1) % SIZE == front;
    }

    bool IsEmpty() {
        return front == -1;
    }

    // Adds a value at the rear, wrapping around to index 0 if needed.
    void Enqueue(int value) {
        if (IsFull()) {
            cout << "Queue overflow: cannot enqueue " << value << ", the queue is full." << endl;
            return;
        }
        if (IsEmpty()) {
            front = 0;
            rear = 0;
        } else {
            rear = (rear + 1) % SIZE;
        }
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
            // last value removed, go back to the empty state
            front = -1;
            rear = -1;
        } else {
            front = (front + 1) % SIZE;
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

    // Prints front to rear. do-while so each value is printed exactly once,
    // even when rear has wrapped around and is smaller than front.
    void Display() {
        if (IsEmpty()) {
            cout << "Queue is empty." << endl;
            return;
        }
        cout << "Queue (front to rear): ";
        int i = front;
        do {
            cout << items[i] << " ";
            i = (i + 1) % SIZE;
        } while (i != (rear + 1) % SIZE);
        cout << endl;
    }

    // Prints the raw indices, handy for checking the wraparound.
    void ShowIndices() {
        cout << "front = " << front << ", rear = " << rear << endl;
    }
};

int main() {
    CircularQueue q;

    cout << "Fill the queue" << endl;
    q.Enqueue(10);
    q.Enqueue(20);
    q.Enqueue(30);
    q.Enqueue(40);
    q.Enqueue(50);
    q.Display();

    cout << "\nDequeue twice, then enqueue 60 and 70 (wraparound)" << endl;
    q.Dequeue();
    q.Dequeue();
    q.Enqueue(60);          // lands at index 0
    q.Enqueue(70);          // lands at index 1
    q.Display();
    q.ShowIndices();        // expect front = 2, rear = 1
    q.Peek();

    cout << "\nTry one more insertion on a full queue" << endl;
    q.Enqueue(80);
    q.Display();

    cout << "\nEmpty the queue, then dequeue and peek on empty" << endl;
    while (!q.IsEmpty()) {
        q.Dequeue();
    }
    q.Display();
    q.Dequeue();
    q.Peek();

    cout << "\nInsert into the empty queue again" << endl;
    q.Enqueue(90);
    q.Enqueue(100);
    q.Display();
    q.ShowIndices();

    return 0;
}