// Name: Shaheer Hasan Khan
// Registration No: 543016
// Section: BSCS-15-D
//
// Lab 11, Task 2: Heap sort (reuses maxHeapify and buildMaxHeap from Task 1).

#include <iostream>
#include <string>
using namespace std;

// Swaps two ints.
void swapInts(int& a, int& b) {
    int temp = a;
    a = b;
    b = temp;
}

// From Task 1: pushes arr[i] down inside the first n elements.
void maxHeapify(int arr[], int n, int i) {
    while (true) {
        int largest = i;
        int left = 2 * i + 1;
        int right = 2 * i + 2;

        if (left < n && arr[left] > arr[largest]) {
            largest = left;
        }
        if (right < n && arr[right] > arr[largest]) {
            largest = right;
        }

        if (largest == i) {
            return;
        }
        swapInts(arr[i], arr[largest]);
        i = largest;
    }
}

// From Task 1: bottom-up build, last non-leaf node back to index 0.
void buildMaxHeap(int arr[], int n) {
    for (int i = n / 2 - 1; i >= 0; i--) {
        maxHeapify(arr, n, i);
    }
}

// Prints the array and puts a | between the active heap [0, heapSize) and the sorted suffix.
void printWithBoundary(const int arr[], int n, int heapSize) {
    if (n == 0) {
        cout << "(empty)";
        return;
    }
    for (int i = 0; i < n; i++) {
        if (i == heapSize) {
            cout << "| ";
        }
        cout << arr[i] << " ";
    }
}

// Sorts ascending. Build the heap once, then keep moving the max to the end of the active heap.
void heapSort(int arr[], int n) {
    buildMaxHeap(arr, n);                       // built only once, never again
    cout << "Built heap: ";
    printWithBoundary(arr, n, n);
    cout << endl;

    for (int end = n - 1; end > 0; end--) {
        swapInts(arr[0], arr[end]);             // biggest of the active heap goes to its final place
        maxHeapify(arr, end, 0);                // active heap is now [0, end), sorted suffix is left alone

        cout << "After swap " << (n - end) << ": ";
        printWithBoundary(arr, n, end);
        cout << endl;
    }
}

// True if the array is in ascending order.
bool isSorted(const int arr[], int n) {
    for (int i = 1; i < n; i++) {
        if (arr[i - 1] > arr[i]) {
            return false;
        }
    }
    return true;
}

// Runs heap sort on one test array and checks the result.
void runTest(const string& label, int arr[], int n) {
    cout << label << endl;
    cout << "Before: ";
    printWithBoundary(arr, n, n);
    cout << endl;

    heapSort(arr, n);

    cout << "After: ";
    printWithBoundary(arr, n, n);
    cout << endl;
    cout << "Sorted: " << (isSorted(arr, n) ? "yes" : "NO") << endl << endl;
}

int main() {
    int lab[] = {35, 12, 43, 8, 51, 27, 19};
    runTest("Lab array: 35, 12, 43, 8, 51, 27, 19", lab, 7);

    int sorted[] = {1, 2, 3, 4, 5, 6};
    runTest("Already sorted: 1, 2, 3, 4, 5, 6", sorted, 6);

    int reversed[] = {6, 5, 4, 3, 2, 1};
    runTest("Reverse sorted: 6, 5, 4, 3, 2, 1", reversed, 6);

    int repeated[] = {4, 2, 4, 2, 4, 1, 1};
    runTest("Repeated values: 4, 2, 4, 2, 4, 1, 1", repeated, 7);

    int empty[1] = {0};
    runTest("Empty array (n = 0)", empty, 0);

    int single[] = {9};
    runTest("Single element", single, 1);

    return 0;
}

// Since lab is not physical, the demonstration question has been answered here below
//
// 1) Why a max-heap gives ascending output:
//   The root of a max-heap is the largest value in the active heap. Swapping it with the last
//   active slot puts that value in its final sorted position. Repeating this fills the array
//   from the right with the next largest value each time, so the result is ascending.
//
// 2) Why buildMaxHeap is not called after every exchange:
//   After the swap only the root is out of place. Both of its subtrees are still valid heaps,
//   so one maxHeapify(arr, end, 0) is enough. Rebuilding the whole heap would waste work.
//
// 3) Why bottom-up build is O(n) but heap sort is O(n log n):
//   In the build, half of the nodes are leaves and need no work, and a node at height h moves
//   down at most h levels. Few nodes are high up and most are near the bottom, so the sum of
//   the heights is about n, which gives O(n). Heap sort does n - 1 heapify calls from the root,
//   and each one can go down log n levels, so the worst case is O(n log n).