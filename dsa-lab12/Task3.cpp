// Name: Shaheer Hasan Khan
// Section: BSCS-15-D
// CMS: 543016
//
// Lab 12, Task 3: Insertion sort.
//
// Task 3 questions answer:
//
// 1) Why sorted input needs no shifts:
//   For every key, the element just before it is already smaller or equal, so the very first
//   check arr[j] > key fails and the loop stops. The key stays where it is. This costs only
//   n - 1 comparisons and 0 shifts.
//
// 2) Why insertion sort works well for nearly sorted input:
//   Each key only has to move past the few elements that are out of order with it. The total
//   work is about n comparisons plus one shift per out-of-order pair, so with only a few
//   misplaced elements it runs close to O(n) instead of O(n^2).
//
// 3) Why arr[j] > key (not arr[j] >= key) keeps equal keys in order:
//   With >, an equal element stops the shifting, so the key is placed after the equal element
//   that was already there and their original order is kept. With >=, the key would be
//   shifted past equal elements and land before them, which reverses their order.

#include <iostream>
#include <string>
using namespace std;

const int MAX_SIZE = 10;

// Counters for the current run.
int comparisons = 0;
int shifts = 0;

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

// Inserts each key into the sorted prefix by shifting larger elements to the right.
void insertionSort(int arr[], int n) {
    for (int i = 1; i < n; i++) {
        int key = arr[i];
        int j = i - 1;
        int shiftsForKey = 0;

        // j >= 0 is checked first, so arr[j] is never read out of bounds.
        while (j >= 0) {
            comparisons++;
            if (arr[j] > key) {
                arr[j + 1] = arr[j];
                shifts++;
                shiftsForKey++;
                j--;
            } else {
                break;
            }
        }
        arr[j + 1] = key;

        cout << "Key " << key << ", shifts " << shiftsForKey << ": ";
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

// Runs insertion sort on a fresh copy of one test array and checks the result.
void runTest(const string& label, const int source[], int n) {
    int arr[MAX_SIZE];
    copyArray(source, arr, n);
    comparisons = 0;
    shifts = 0;

    cout << label << endl;
    cout << "Before: ";
    printArray(arr, n);
    cout << endl;

    insertionSort(arr, n);

    cout << "After: ";
    printArray(arr, n);
    cout << endl;
    cout << "Comparisons: " << comparisons << endl;
    cout << "Shifts: " << shifts << endl;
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

    int nearlySorted[] = {1, 2, 4, 3, 5}; // As per docx instructions given.
    runTest("Nearly sorted: 1, 2, 4, 3, 5", nearlySorted, 5);

    int repeated[] = {4, -1, 4, 2, -1}; // As per docx instructions given.
    runTest("Repeated and negative values: 4, -1, 4, 2, -1", repeated, 5);

    int single[] = {7};                 // As per docx instructions given.
    runTest("Single element: 7", single, 1);

    int empty[1] = {0};                 // As per docx instructions given.
    runTest("Empty array (n = 0)", empty, 0);

    return 0;
}