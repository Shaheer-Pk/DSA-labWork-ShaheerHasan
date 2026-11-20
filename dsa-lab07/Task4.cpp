// Name: Shaheer Hasan Khan
// Registration No: 543016
// Section: BSCS-15-D
//
// Lab 07, Task 4: Students taking turns on a shared computer,
// simulated with the circular queue from Task 3 plus RotateTurn().

#include <iostream>
using namespace std;

class CircularQueue {
private:
    static const int SIZE = 5;   // capacity is fixed at 5
    int items[SIZE];
    int front;                   // index of the oldest value, -1 when empty
    int rear;                    // index of the newest value, -1 when empty

    // Silent insert at rear, used by Enqueue() and RotateTurn().
    // Caller must make sure the queue is not full.
    void insertRear(int value) {
        // Very first insert
        if (IsEmpty()) {
            front = 0;
            rear = 0;
        } else {
            rear = (rear + 1) % SIZE;
        }
        items[rear] = value;
    }

    // Silent removal from front, returns the removed value.
    // Caller must make sure the queue is not empty.
    // This is a helper function btw
    int removeFront() {
        int value = items[front];
        if (front == rear) {
            front = -1;
            rear = -1;
        } else {
            front = (front + 1) % SIZE;
        }
        return value;
    }

public:
    CircularQueue() {
        front = -1;
        rear = -1;
    }

    bool IsFull() {
        return (rear + 1) % SIZE == front;
    }

    bool IsEmpty() {
        return front == -1;
    }

    void Enqueue(int value) {
        if (IsFull()) {
            cout << "Queue overflow: cannot enqueue " << value << ", the queue is full." << endl;
            return;
        }
        insertRear(value);
        cout << "Enqueued " << value << endl;
    }

    void Dequeue() {
        if (IsEmpty()) {
            cout << "Queue is empty, cannot dequeue." << endl;
            return;
        }
        cout << "Dequeued " << removeFront() << endl;
    }

    void Peek() {
        if (IsEmpty()) {
            cout << "Cannot peek, the queue is empty." << endl;
            return;
        }
        cout << "Front element is " << items[front] << endl;
    }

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

    // Number of values currently stored, used to check nobody gets lost.
    // Helper function btw
    int Count() {
        if (IsEmpty()) {
            return 0;
        }
        return (rear - front + SIZE) % SIZE + 1;
    }

    // Gives the front student a turn, then sends them to the back of the line.
    // ACTUAL TASK QUESTION
    void RotateTurn() {
        if (IsEmpty()) {
            cout << "No students waiting, nothing to rotate." << endl;
            return;
        }
        int id = removeFront();     // save the front ID and remove it
        insertRear(id);             // always fits, we just freed a slot
        cout << "Served student " << id << endl;
        Display();
    }
};

int main() {
    CircularQueue lab;

    cout << "Students join the queue" << endl;
    lab.Enqueue(101);
    lab.Enqueue(102);
    lab.Enqueue(103);
    lab.Display();

    cout << "\nTwo turns" << endl;
    lab.RotateTurn();       // expect 102 103 101
    lab.RotateTurn();       // expect 103 101 102
    cout << "Students in queue: " << lab.Count() << endl;

    cout << "\nFive turns in a loop" << endl;
    for (int turn = 1; turn <= 5; turn++) {
        cout << "Turn " << turn << ": ";
        lab.RotateTurn();
        cout << endl;
    }
    cout << "Students in queue: " << lab.Count() << endl;

    // To test empty case
    
    cout << "\nRotate an empty queue" << endl;
    CircularQueue emptyLab;
    emptyLab.RotateTurn();

    // To test one student case
    cout << "\nRotate a queue with one student" << endl;
    CircularQueue oneStudent;
    oneStudent.Enqueue(201);
    oneStudent.RotateTurn();
    cout << "Students in queue: " << oneStudent.Count() << endl;

    return 0;
}