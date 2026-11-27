// Name: Shaheer Hasan Khan
// Registration No: 543016
// Section: BSCS-15-D
//
// Lab 11, Task 5: Selection sort, plus a comparison with both bubble sorts.

#include <iostream>
#include <iomanip>
#include <string>
using namespace std;

// Holds the two numbers we record for every sort.
struct Counts {
    int comparisons;
    int swaps;
};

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

// Selection sort that returns its counts. show decides if the array is printed after each pass.
Counts selectionSortCounted(int arr[], int n, bool show) {
    Counts c = {0, 0};

    for (int i = 0; i < n - 1; i++) {
        int minIndex = i;
        for (int j = i + 1; j < n; j++) {
            c.comparisons++;                         // only comparisons between array elements
            if (arr[j] < arr[minIndex]) {
                minIndex = j;
            }
        }

        if (minIndex != i) {                         // swap only when the minimum is somewhere else
            int temp = arr[i];
            arr[i] = arr[minIndex];
            arr[minIndex] = temp;
            c.swaps++;
        }

        if (show) {
            cout << "Pass " << (i + 1) << ": ";
            printArray(arr, n);
            cout << endl;
        }
    }
    return c;
}

// The version asked for in the lab: sorts, prints every pass and prints the counts.
void selectionSort(int arr[], int n) {
    Counts c = selectionSortCounted(arr, n, true);
    cout << "Comparisons: " << c.comparisons << ", swaps: " << c.swaps << endl;
}

// Bubble sort from Task 4 (counts only, no printing, used for the comparison table).
Counts bubbleSortCounted(int arr[], int n) {
    Counts c = {0, 0};
    for (int pass = 0; pass < n - 1; pass++) {
        for (int j = 0; j < n - 1 - pass; j++) {
            c.comparisons++;
            if (arr[j] > arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
                c.swaps++;
            }
        }
    }
    return c;
}

// Optimized bubble sort from Task 4 (counts only).
Counts bubbleSortOptimizedCounted(int arr[], int n) {
    Counts c = {0, 0};
    for (int pass = 0; pass < n - 1; pass++) {
        bool swapped = false;
        for (int j = 0; j < n - 1 - pass; j++) {
            c.comparisons++;
            if (arr[j] > arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
                c.swaps++;
                swapped = true;
            }
        }
        if (!swapped) {
            break;
        }
    }
    return c;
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

// Copies src into dst.
void copyArray(const int src[], int dst[], int n) {
    for (int i = 0; i < n; i++) {
        dst[i] = src[i];
    }
}

// Prints one row of the comparison table.
void printRow(const string& name, Counts c) {
    cout << "    " << left << setw(20) << name << setw(14) << c.comparisons << c.swaps << endl;
}

// Runs selection sort with printing, then prints the counts of all three sorts side by side.
void runTest(const string& label, const int original[], int n) {
    int copy[10];                                    // all test arrays are smaller than 10

    cout << label << endl;

    copyArray(original, copy, n);
    cout << "Selection sort, start: ";
    printArray(copy, n);
    cout << endl;
    selectionSort(copy, n);
    cout << "Sorted: " << (isSorted(copy, n) ? "yes" : "NO") << endl;

    cout << "Counts on fresh copies:" << endl;
    cout << "    " << left << setw(20) << "Sort" << setw(14) << "Comparisons" << "Swaps" << endl;
    copyArray(original, copy, n);
    printRow("Bubble", bubbleSortCounted(copy, n));
    copyArray(original, copy, n);
    printRow("Bubble optimized", bubbleSortOptimizedCounted(copy, n));
    copyArray(original, copy, n);
    printRow("Selection", selectionSortCounted(copy, n, false));
    cout << endl;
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

// Again since no physical viva/Q&A as lab is online, hence it's been answered here below:
//
// Why selection sort still scans sorted input:
//   It has no way to know the rest is sorted until it has looked at all of it. Every pass scans
//   the whole unsorted part to find the minimum, so the comparisons are always n(n-1)/2.
//   Only the swaps drop to 0 on sorted input, because the minimum is already in place.
//
// Why at most n - 1 swaps:
//   Each pass does at most one swap, and there are n - 1 passes (the last element is already
//   in place when the others are). So the swaps never go above n - 1.
//
// Viva check: stability, worst case time and extra space
//   Heap sort:      not stable. Worst case O(n log n).
//   Bubble sort:    stable (it only swaps when left > right, never on equal keys). Worst case O(n^2).
//   Selection sort: not stable in the usual swap version. Worst case O(n^2).
//
//   Stability example: records (2, A), (2, B), (1, C) sorted by the number.
//   Selection sort swaps (2, A) with (1, C) in pass 1 and gives (1, C), (2, B), (2, A).
//   B now comes before A, so the original order of equal keys was lost. Bubble sort would give
//   (1, C), (2, A), (2, B), where A stays before B.
//
//   Extra space of my heapify: O(1). It is written as a loop with a few int variables, so it
//   does not use recursion stack. A recursive heapify would use O(log n) stack space.