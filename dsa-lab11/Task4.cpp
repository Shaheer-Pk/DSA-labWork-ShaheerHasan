// Name: Shaheer Hasan Khan
// Registration No: 543016
// Section: BSCS-15-D
//
// Lab 11, Task 4: Bubble sort and optimized bubble sort with comparison and swap counts.

#include <iostream>
#include <string>
using namespace std;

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

// Normal bubble sort: always n - 1 passes, the unsorted part shrinks by one each pass.
void bubbleSort(int arr[], int n) {
    int comparisons = 0;
    int swaps = 0;

    for (int pass = 0; pass < n - 1; pass++) {
        for (int j = 0; j < n - 1 - pass; j++) {
            comparisons++;                           // one comparison between two array elements
            if (arr[j] > arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
                swaps++;
            }
        }
        cout << "Pass " << (pass + 1) << ": ";
        printArray(arr, n);
        cout << endl;
    }
    cout << "Comparisons: " << comparisons << ", swaps: " << swaps << endl;
}

// Optimized version: same as above, but stops after a pass in which nothing was swapped.
void bubbleSortOptimized(int arr[], int n) {
    int comparisons = 0;
    int swaps = 0;

    for (int pass = 0; pass < n - 1; pass++) {
        bool swapped = false;
        for (int j = 0; j < n - 1 - pass; j++) {
            comparisons++;
            if (arr[j] > arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
                swaps++;
                swapped = true;
            }
        }
        cout << "Pass " << (pass + 1) << ": ";
        printArray(arr, n);
        cout << endl;

        if (!swapped) {
            break;                                   // no swaps means everything is already in order
        }
    }
    cout << "Comparisons: " << comparisons << ", swaps: " << swaps << endl;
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

// Runs both versions on fresh copies of the same input.
void runTest(const string& label, const int original[], int n) {
    int copy[10];                                    // all test arrays are smaller than 10

    cout << label << endl;

    for (int i = 0; i < n; i++) {
        copy[i] = original[i];
    }
    cout << "Bubble sort, start: ";
    printArray(copy, n);
    cout << endl;
    bubbleSort(copy, n);
    cout << "Sorted: " << (isSorted(copy, n) ? "yes" : "NO") << endl;

    for (int i = 0; i < n; i++) {
        copy[i] = original[i];                       // fresh copy again for the second version
    }
    cout << "Optimized bubble sort, start: ";
    printArray(copy, n);
    cout << endl;
    bubbleSortOptimized(copy, n);
    cout << "Sorted: " << (isSorted(copy, n) ? "yes" : "NO") << endl << endl;
}

int main() {
    int a[] = {5, 1, 4, 2, 8};
    int b[] = {1, 2, 4, 5, 8};
    int c[] = {8, 5, 4, 2, 1};
    int repeated[] = {3, 1, 3, 2, 1, 2};
    int empty[1] = {0};
    int single[] = {7};

    runTest("Array 5, 1, 4, 2, 8", a, 5);
    runTest("Already sorted: 1, 2, 4, 5, 8", b, 5);
    runTest("Reverse sorted: 8, 5, 4, 2, 1", c, 5);
    runTest("Repeated values: 3, 1, 3, 2, 1, 2", repeated, 6);
    runTest("Empty array (n = 0)", empty, 0);
    runTest("Single element", single, 1);

    return 0;
}
// Answer to question asked in task 4 below:
//
// Why the optimized version needs only one pass on sorted input:
//   On sorted input no pair is out of order, so the first pass makes zero swaps and swapped
//   stays false. The loop breaks right after that pass, so only n - 1 comparisons are done.
//   The normal version still runs all n - 1 passes, which is about n(n-1)/2 comparisons.