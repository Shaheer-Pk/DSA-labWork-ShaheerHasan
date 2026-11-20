// Name: Shaheer Hasan Khan
// Registration No: 543016
// Section: BSCS-15-D
//
// Lab 07, Task 5: Deque implemented with a circular array.

#include <iostream>
using namespace std;

class ArrayDeque {
private:
    static const int SIZE = 5;   // capacity is fixed at 5
    int items[SIZE];
    int front;                   // index of the first value, -1 when empty
    int rear;                    // index of the last value, -1 when empty

public:
    ArrayDeque() {
        front = -1;
        rear = -1;
    }

    bool IsFull() {
        return (rear + 1) % SIZE == front;
    }

    bool IsEmpty() {
        return front == -1;
    }

    // Adds a value before the current front, moving front backwards.
    void InsertFront(int value) {
        if (IsFull()) {
            cout << "Deque overflow: cannot insert " << value << " at front, the deque is full." << endl;
            return;
        }
        if (IsEmpty()) {
            // Very first insert
            front = 0;
            rear = 0;
        } else {
            front = (front + SIZE - 1) % SIZE;
        }
        items[front] = value;
        cout << "Inserted " << value << " at front" << endl;
    }

    // Adds a value after the current rear, moving rear forwards.
    void InsertRear(int value) {
        if (IsFull()) {
            cout << "Deque overflow: cannot insert " << value << " at rear, the deque is full." << endl;
            return;
        }
        if (IsEmpty()) {
            // Very first insert
            front = 0;
            rear = 0;
        } else {
            rear = (rear + 1) % SIZE;
        }
        items[rear] = value;
        cout << "Inserted " << value << " at rear" << endl;
    }

    // Removes the front value and prints it.
    void DeleteFront() {
        if (IsEmpty()) {
            cout << "Deque is empty, cannot delete from front." << endl;
            return;
        }
        cout << "Deleted " << items[front] << " from front" << endl;
        if (front == rear) {
            front = -1;         // that was the only value
            rear = -1;
        } else {
            front = (front + 1) % SIZE;
        }
    }

    // Removes the rear value and prints it.
    void DeleteRear() {
        if (IsEmpty()) {
            cout << "Deque is empty, cannot delete from rear." << endl;
            return;
        }
        cout << "Deleted " << items[rear] << " from rear" << endl;
        if (front == rear) {
            front = -1;
            rear = -1;
        } else {
            rear = (rear + SIZE - 1) % SIZE;    // e.g if front is 3 rear is 2 we get ((2+4)%5) = 1 aka rear is now 1 step back
        }
    }

    // Prints front to rear, each value once even when the indices wrap.
    void Display() {
        if (IsEmpty()) {
            cout << "Deque is empty." << endl;
            return;
        }
        cout << "Deque (front to rear): ";
        int i = front;
        do {
            cout << items[i] << " ";
            i = (i + 1) % SIZE;
        } while (i != (rear + 1) % SIZE);
        cout << endl;
    }
};

int main() {
    ArrayDeque d;

    cout << "Build from empty: 20 at rear, 10 at front, 30 at rear" << endl;
    d.InsertRear(20);
    d.InsertFront(10);
    d.InsertRear(30);
    d.Display();

    cout << "\nDelete from rear, then from front" << endl;
    d.DeleteRear();
    d.DeleteFront();
    d.Display();

    cout << "\nFill it up: 5 at front, 30 and 40 at rear, 1 at front" << endl;
    d.InsertFront(5);
    d.InsertRear(30);
    d.InsertRear(40);
    d.InsertFront(1);
    d.Display();

    cout << "\nTry to insert into the full deque at both ends" << endl;
    d.InsertFront(99);
    d.InsertRear(99);
    d.Display();

    cout << "\nOnly value deleted from the front, then delete from empty" << endl;
    ArrayDeque frontRun;
    frontRun.InsertRear(7);
    frontRun.DeleteFront();
    frontRun.Display();
    frontRun.DeleteFront();
    frontRun.DeleteRear();

    cout << "\nOnly value deleted from the rear, then delete from empty" << endl;
    ArrayDeque rearRun;
    rearRun.InsertFront(8);
    rearRun.DeleteRear();
    rearRun.Display();
    rearRun.DeleteRear();
    rearRun.DeleteFront();

    return 0;
}