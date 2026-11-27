// Name: Shaheer Hasan Khan
// Registration No: 543016
// Section: BSCS-15-D
//
// Lab 11, Task 1: Building a max heap

#include <iostream>
#include <string>
using namespace std;

// Swaps two ints, small helper so the heap code stays readable.
void swapInts(int& a, int& b) {
    int temp = a;
    a = b;
    b = temp;
}

// Pushes arr[i] down until both of its children are smaller (or it becomes a leaf).
// Only looks at indices below n, so a sorted suffix or unused slots are never touched.
// Written as a loop instead of recursion, so it needs no extra stack space.
void maxHeapify(int arr[], int n, int i) {
    while (true) {
        int largest = i;
        int left = 2 * i + 1;
        int right = 2 * i + 2;

        // check the index against n before reading the array
        if (left < n && arr[left] > arr[largest]) {
            largest = left;
        }
        if (right < n && arr[right] > arr[largest]) {
            largest = right;
        }

        if (largest == i) {
            return;                      // parent is already the biggest, heap property holds here
        }
        swapInts(arr[i], arr[largest]);
        i = largest;                     // keep going down into the child we just changed
    }
}

// Bottom-up construction: start from the last non-leaf node and heapify back to index 0.
void buildMaxHeap(int arr[], int n) {
    for (int i = n / 2 - 1; i >= 0; i--) {
        maxHeapify(arr, n, i);
    }
}

// Prints the array on one line.
void printArray(const int arr[], int n) {
    if (n == 0) {
        cout << "(empty)";
        return;
    }
    for (int i = 0; i < n; i++) {
        cout << arr[i] << " ";
    }
}

// Prints the complete binary tree level by level (this is the "drawing" for the notebook).
void printTree(const int arr[], int n) {
    if (n == 0) {
        cout << "    (empty tree)" << endl;
        return;
    }
    int start = 0;
    int width = 1;
    int level = 0;
    while (start < n) {
        cout << "    Level " << level << ": ";
        for (int k = start; k < start + width && k < n; k++) {
            cout << arr[k] << " ";
        }
        cout << endl;
        start += width;
        width *= 2;
        level++;
    }
}

// Checks parent >= children at every non-leaf node. Prints each check if verbose is true.
bool verifyMaxHeap(const int arr[], int n, bool verbose) {
    bool ok = true;
    for (int i = 0; i < n / 2; i++) {
        int left = 2 * i + 1;
        int right = 2 * i + 2;

        bool nodeOk = true;
        if (left < n && arr[i] < arr[left]) {
            nodeOk = false;
        }
        if (right < n && arr[i] < arr[right]) {
            nodeOk = false;
        }

        if (verbose) {
            cout << "    node " << arr[i] << " (index " << i << ")";
            cout << " left " << arr[left];
            if (right < n) {
                cout << " right " << arr[right];
            }
            cout << (nodeOk ? "  ok" : "  VIOLATION") << endl;
        }
        if (!nodeOk) {
            ok = false;
        }
    }
    return ok;
}

// Runs one full test: before, build, after, verify.
void runTest(const string& label, int arr[], int n, bool verbose) {
    cout << label << endl;
    cout << "Before: ";
    printArray(arr, n);
    cout << endl;
    printTree(arr, n);

    buildMaxHeap(arr, n);

    cout << "After:  ";
    printArray(arr, n);
    cout << endl;
    printTree(arr, n);

    if (verbose) {
        cout << "Parent-child check:" << endl;
    }
    // call it on its own line first, so its printing does not get mixed into the line below
    bool ok = verifyMaxHeap(arr, n, verbose);
    cout << "Heap property holds: " << (ok ? "yes" : "NO") << endl << endl;
}

int main() {
    int main7[] = {35, 12, 43, 8, 51, 27, 19};
    runTest("Lab array: 35, 12, 43, 8, 51, 27, 19", main7, 7, true);

    int empty[1] = {0};                  // n = 0 so the value is never used
    runTest("Empty array (n = 0)", empty, 0, false);

    int single[] = {42};
    runTest("Single element", single, 1, false);

    int repeated[] = {7, 7, 7, 7, 7};
    runTest("All repeated values: 7, 7, 7, 7, 7", repeated, 5, false);

    int mixed[] = {4, 9, 4, 9, 1, 4};
    runTest("Some repeated values: 4, 9, 4, 9, 1, 4", mixed, 6, false);

    return 0;
}