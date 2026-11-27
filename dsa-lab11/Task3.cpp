// Name: Shaheer Hasan Khan
// Registration No: 543016
// Section: BSCS-15-D
//
// Lab 11, Task 3: Heap based priority queue (max-heap of Job records).
// Runs the lab test sequence first, then opens the menu.

#include <iostream>
using namespace std;

const int CAPACITY = 20;

struct Job {
    int id;
    int priority;
};

// Swaps two whole Job records, so an ID always stays paired with its priority.
void swapJobs(Job& a, Job& b) {
    Job temp = a;
    a = b;
    b = temp;
}

// Moves the job at index i up while it has a higher priority than its parent.
void siftUp(Job heap[], int i) {
    while (i > 0) {
        int parent = (i - 1) / 2;
        if (heap[i].priority > heap[parent].priority) {
            swapJobs(heap[i], heap[parent]);
            i = parent;
        } else {
            return;                      // parent is bigger, we are done
        }
    }
}

// Moves the job at index i down (same logic as maxHeapify in Task 1, but compares priority only).
void siftDown(Job heap[], int size, int i) {
    while (true) {
        int largest = i;
        int left = 2 * i + 1;
        int right = 2 * i + 2;

        if (left < size && heap[left].priority > heap[largest].priority) {
            largest = left;
        }
        if (right < size && heap[right].priority > heap[largest].priority) {
            largest = right;
        }

        if (largest == i) {
            return;
        }
        swapJobs(heap[i], heap[largest]);
        i = largest;
    }
}

// Adds a job at the end, then sifts it up. Returns false if the queue is full.
bool insertJob(Job heap[], int& size, int capacity, Job item) {
    if (size >= capacity) {
        return false;
    }
    heap[size] = item;
    size++;
    siftUp(heap, size - 1);
    return true;
}

// Copies the top job into item without changing the queue. Returns false if empty.
bool peekJob(const Job heap[], int size, Job& item) {
    if (size == 0) {
        return false;
    }
    item = heap[0];
    return true;
}

// Takes out the top job: save the root, move the last job to the root, shrink, sift down.
bool removeJob(Job heap[], int& size, Job& item) {
    if (size == 0) {
        return false;
    }
    item = heap[0];
    heap[0] = heap[size - 1];
    size--;
    siftDown(heap, size, 0);             // when size is 0 now, this does nothing
    return true;
}

// Prints every job in array order. This is heap order, NOT the order jobs will be served.
void displayJobs(const Job heap[], int size) {
    cout << "Heap order (array order, not service order), size " << size << ":" << endl;
    if (size == 0) {
        cout << "(queue is empty)" << endl;
        return;
    }
    for (int i = 0; i < size; i++) {
        cout << "[" << i << "] ID " << heap[i].id << ", priority " << heap[i].priority << endl;
    }
}

// True if an ID or a priority is already in the queue (the lab says both must be unique).
bool hasDuplicate(const Job heap[], int size, Job item) {
    for (int i = 0; i < size; i++) {
        if (heap[i].id == item.id || heap[i].priority == item.priority) {
            return true;
        }
    }
    return false;
}

// Small wrapper for the tests, inserts and prints what happened.
void testInsert(Job heap[], int& size, int id, int priority) {
    Job item = {id, priority};
    bool ok = insertJob(heap, size, CAPACITY, item);
    cout << "Insert (" << id << ", " << priority << "): " << (ok ? "done" : "FAILED, queue is full") << ", size " << size << endl;
}

// Small wrapper for the tests, removes and prints what happened.
void testRemove(Job heap[], int& size) {
    Job item;
    if (removeJob(heap, size, item)) {
        cout << "Removed job " << item.id << " (priority " << item.priority << "), size " << size << endl;
    } else {
        cout << "Remove failed, queue is empty" << endl;
    }
}

void runTests() {
    Job heap[CAPACITY];
    int size = 0;
    Job item;

    cout << "Test sequence from the lab" << endl;
    testInsert(heap, size, 101, 3);
    testInsert(heap, size, 102, 5);
    testInsert(heap, size, 103, 1);
    testInsert(heap, size, 104, 4);
    displayJobs(heap, size);

    int sizeBefore = size;
    if (peekJob(heap, size, item)) {
        cout << "Peek: job " << item.id << " (priority " << item.priority << ")" << endl;
    }
    cout << "Size unchanged after peek: " << (size == sizeBefore ? "yes" : "NO") << endl;

    testRemove(heap, size);              // should be 102
    testInsert(heap, size, 105, 6);
    displayJobs(heap, size);

    cout << "Removing everything left (expect 105, 104, 101, 103): " << endl;
    while (size > 0) {
        testRemove(heap, size);
    }

    cout << "\nEmpty queue" << endl;
    cout << "  Peek on empty queue returns " << (peekJob(heap, size, item) ? "true" : "false") << endl;
    testRemove(heap, size);

    cout << "\nFull queue" << endl;
    for (int i = 1; i <= CAPACITY; i++) {
        Job j = {200 + i, i * 2};        // unique IDs and unique priorities
        insertJob(heap, size, CAPACITY, j);
    }
    cout << "  Filled the queue with " << size << " jobs" << endl;
    testInsert(heap, size, 999, 999);    // one more than capacity, must fail
    cout << "  Size is still " << size << endl << endl;
}

int main() {
    runTests();

    Job heap[CAPACITY];
    int size = 0;                        // the menu starts with a fresh empty queue
    int choice = 0;

    do {
        cout << "=== Job Queue Menu ===" << endl;
        cout << "1. Insert" << endl;
        cout << "2. Peek" << endl;
        cout << "3. Remove" << endl;
        cout << "4. Display" << endl;
        cout << "5. Exit" << endl;
        cout << "Choice: ";
        if (!(cin >> choice)) {
            break;                       // input ended, leave cleanly
        }

        if (choice == 1) {
            Job item;
            cout << "Job ID: ";
            cin >> item.id;
            cout << "Priority: ";
            cin >> item.priority;
            if (hasDuplicate(heap, size, item)) {
                cout << "ID and priority must both be unique, job not added" << endl;
            } else if (insertJob(heap, size, CAPACITY, item)) {
                cout << "Job added" << endl;
            } else {
                cout << "Queue is full" << endl;
            }
        } else if (choice == 2) {
            Job item;
            if (peekJob(heap, size, item)) {
                cout << "Next job: ID " << item.id << ", priority " << item.priority << endl;
            } else {
                cout << "Queue is empty" << endl;
            }
        } else if (choice == 3) {
            Job item;
            if (removeJob(heap, size, item)) {
                cout << "Served job: ID " << item.id << ", priority " << item.priority << endl;
            } else {
                cout << "Queue is empty" << endl;
            }
        } else if (choice == 4) {
            displayJobs(heap, size);
        } else if (choice != 5) {
            cout << "Invalid choice" << endl;
        }
        cout << endl;
    } while (choice != 5);

    return 0;
}

// Answers for the questions given for task 3 below:
//
// Insertion: worst case O(log n). The new job is added at the end and can move up at most the
//            height of the heap, which is about log2(n) levels.
// Removal:   worst case O(log n). The job moved to the root can sink down at most the height.
// Peek:      O(1). It only reads heap[0].
//
// Difference from a normal FIFO queue:
//   A FIFO queue serves jobs in the order they arrived. This queue always serves the job with the
//   highest priority number first, no matter when it arrived. That is why the display shows heap
//   order: the array is only partly ordered (parent >= children), so it is not the service order.