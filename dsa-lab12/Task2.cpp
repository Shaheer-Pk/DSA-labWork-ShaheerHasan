// Name: Shaheer Hasan Khan
// Section: BSCS-15-D
// CMS: 543016
//
// Lab 12, Task 2: Selection sort.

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

// Finds the minimum of the unsorted part and places it at the next position.
void selectionSort(int arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        int minIndex = i;
        for (int j = i + 1; j < n; j++) {
            comparisons++;
            if (arr[j] < arr[minIndex]) {
                minIndex = j;
            }
        }

        // Swap only when the minimum is at a different index.
        if (minIndex != i) {
            swapInts(arr[i], arr[minIndex]);
            swaps++;
        }

        cout << "After pass " << (i + 1) << ": ";
        printArray(arr, n);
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

// Runs selection sort on a fresh copy of one test array and checks the result.
void runTest(const string& label, const int source[], int n) {
    int arr[MAX_SIZE];
    copyArray(source, arr, n);
    comparisons = 0;
    swaps = 0;

    cout << label << endl;
    cout << "Before: ";
    printArray(arr, n);
    cout << endl;

    selectionSort(arr, n);

    cout << "After: ";
    printArray(arr, n);
    cout << endl;
    cout << "Comparisons: " << comparisons << endl;
    cout << "Swaps: " << swaps << endl;
    cout << "Sorted: " << (isSorted(arr, n) ? "yes" : "NO") << endl;
    cout << "Same values: " << (sameFrequencies(source, arr, n) ? "yes" : "NO") << endl << endl;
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