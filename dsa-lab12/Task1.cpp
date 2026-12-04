// Name: Shaheer Hasan Khan
// Section: BSCS-15-D
// CMS: 543016
//
// Lab 12, Task 1: Bubble sort (normal and optimized).
//
// Task 1 questions answer:
//
// 1) Why the optimized version stops early on {1, 2, 4, 5, 6}:
//   The array is already sorted, so the first pass compares every neighbouring pair and
//   swaps nothing. The swapped flag stays false, which proves the array is sorted, so the
//   optimized version stops after 1 pass (4 comparisons). The normal version still runs all
//   n - 1 = 4 passes (10 comparisons) even though nothing moves.

#include <iostream>
#include <string>
using namespace std;

const int MAX_SIZE = 10;

// Counters for the current run.
int comparisons = 0;
int swaps = 0;

// Swaps two ints.
void swapInts(int& a, int& b) {
    int temp = a;
    a = b;
    b = temp;
}

// Prints the array on one line.
void printArray(const int arr[], int n) {
    if (n == 0) {
        cout << "(empty)";
        return;
    }
    for (int i = 0; i < n; i++) {
        if (i > 0) {
            cout << " ";
        }
        cout << arr[i];
    }
}

// Copies n elements so every test starts with a fresh array.
void copyArray(const int source[], int copy[], int n) {
    for (int i = 0; i < n; i++) {
        copy[i] = source[i];
    }
}

// Normal bubble sort: n - 1 passes, the unsorted part shrinks by one each pass.
void bubbleSort(int arr[], int n) {
    for (int pass = 1; pass < n; pass++) {
        for (int j = 0; j < n - pass; j++) {
            comparisons++;
            if (arr[j] > arr[j + 1]) {
                swapInts(arr[j], arr[j + 1]);
                swaps++;
            }
        }
        cout << "After pass " << pass << ": ";
        printArray(arr, n);
        cout << endl;
    }
}

// Optimized bubble sort: stops after a pass with no swaps.
void bubbleSortOptimized(int arr[], int n) {
    for (int pass = 1; pass < n; pass++) {
        bool swapped = false;
        for (int j = 0; j < n - pass; j++) {
            comparisons++;
            if (arr[j] > arr[j + 1]) {
                swapInts(arr[j], arr[j + 1]);
                swaps++;
                swapped = true;
            }
        }
        cout << "After pass " << pass << ": ";
        printArray(arr, n);
        cout << endl;

        if (!swapped) {
            break;
        }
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

// True if every value appears the same number of times in both arrays.
bool sameFrequencies(const int source[], const int arr[], int n) {
    for (int i = 0; i < n; i++) {
        int inSource = 0;
        int inArr = 0;
        for (int k = 0; k < n; k++) {
            if (source[k] == source[i]) {
                inSource++;
            }
            if (arr[k] == source[i]) {
                inArr++;
            }
        }
        if (inSource != inArr) {
            return false;
        }
    }
    return true;
}

// Runs one version of bubble sort on a fresh copy of the source array.
void runVersion(const int source[], int n, bool optimized) {
    int arr[MAX_SIZE];
    copyArray(source, arr, n);
    comparisons = 0;
    swaps = 0;

    cout << (optimized ? "Optimized bubble sort" : "Normal bubble sort") << endl;
    cout << "Before: ";
    printArray(arr, n);
    cout << endl;

    if (optimized) {
        bubbleSortOptimized(arr, n);
    } else {
        bubbleSort(arr, n);
    }

    cout << "After: ";
    printArray(arr, n);
    cout << endl;
    cout << "Comparisons: " << comparisons << endl;
    cout << "Swaps: " << swaps << endl;
    cout << "Sorted: " << (isSorted(arr, n) ? "yes" : "NO") << endl;
    cout << "Same values: " << (sameFrequencies(source, arr, n) ? "yes" : "NO") << endl << endl;
}

// Runs both versions on one test array.
void runTest(const string& label, const int source[], int n) {
    cout << label << endl << endl;
    runVersion(source, n, false);
    runVersion(source, n, true);
}

int main() {
    int mixed[] = {6, 2, 4, 5, 1};      // As per docx instructions given.
    runTest("Mixed order: 6, 2, 4, 5, 1", mixed, 5);

    int sorted[] = {1, 2, 4, 5, 6};     // As per docx instructions given.
    runTest("Already sorted: 1, 2, 4, 5, 6", sorted, 5);

    int reversed[] = {6, 5, 4, 2, 1};   // As per docx instructions given.
    runTest("Reverse sorted: 6, 5, 4, 2, 1", reversed, 5);

    int repeated[] = {4, -1, 4, 2, -1}; // As per docx instructions given.
    runTest("Repeated and negative values: 4, -1, 4, 2, -1", repeated, 5);

    int single[] = {7};                 // As per docx instructions given.
    runTest("Single element: 7", single, 1);

    int empty[1] = {0};                 // As per docx instructions given.
    runTest("Empty array (n = 0)", empty, 0);

    return 0;
}