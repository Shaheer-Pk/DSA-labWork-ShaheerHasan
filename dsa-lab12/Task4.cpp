// Name: Shaheer Hasan Khan
// Section: BSCS-15-D
// CMS: 543016
//
// Lab 12, Task 4: Quick sort with Lomuto partitioning.
//
// Task 4 questions answer:
//
// 1) Does one partition call sort the entire array? (Viva question)
//   No. One partition only puts the pivot in its final index, with values <= pivot on its
//   left and values > pivot on its right. Each side is still unsorted. For example, one
//   partition of {5, 4, 3, 2, 1} gives {1, 4, 3, 2, 5}: only 1 is in its final place.
//
// 2) Why the pivot must be excluded from both recursive calls: (Viva Question)
//   After partition the pivot is already in its final sorted position, so it never needs to
//   move again. Including it would also break the recursion: the pivot is the last element of
//   the range low to p, so partitioning that range would pick the same pivot, return p again
//   and repeat the same call forever. Excluding it makes both ranges smaller.
//
// 3) Why quick sort can take O(n^2) time with this pivot rule: (Viva Question)
//   The pivot is always the last element. On sorted, reverse sorted or all equal input it is
//   the smallest or largest value of its range, so each partition removes only the pivot.
//   The scans cost (n - 1) + (n - 2) + ... + 1 = n(n - 1) / 2 comparisons, which is O(n^2),
//   and the recursion goes n levels deep.
//
// 4) Why this pivot rule can give an empty side and an n - 1 side: (Question just above the viva question)
//   If the pivot is the largest (or equal to all the others), every arr[j] <= pivot, so i
//   reaches high - 1 and the pivot stays at high. The left range has n - 1 elements and the
//   right range (high + 1 to high) is empty. If the pivot is strictly the smallest, no
//   element is <= pivot, so the pivot moves to low. The left range (low to low - 1) is empty
//   and the right range has n - 1 elements.
//
// 5) Why the recursive ranges still become smaller: (Question just above the viva question)
//   The pivot index p is always inside low to high, and both recursive ranges skip index p.
//   So each range has at least one element fewer than the range it came from, and the
//   recursion ends when a range has fewer than two elements.

#include <iostream>
#include <string>
using namespace std;

const int MAX_SIZE = 10;

// Counter for the current run (comparisons of arr[j] with the pivot).
int comparisons = 0;

// Size of the whole array, only used for printing.
int arraySize = 0;

// When true, the partition prints i and the array after every j.
bool showScanSteps = false;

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

// Prints the array with the pivot position marked as [x].
void printWithPivot(const int arr[], int n, int pivotIndex) {
    for (int i = 0; i < n; i++) {
        if (i > 0) {
            cout << " ";
        }
        if (i == pivotIndex) {
            cout << "[" << arr[i] << "]";
        } else {
            cout << arr[i];
        }
    }
}

// Prints a recursive range and says if it is empty.
void printRange(const string& name, int start, int end) {
    cout << name << " range: " << start << " to " << end;
    if (start > end) {
        cout << " (empty)";
    }
    cout << endl;
}

// Copies n elements so every test starts with a fresh array.
void copyArray(const int source[], int copy[], int n) {
    for (int i = 0; i < n; i++) {
        copy[i] = source[i];
    }
}

// Lomuto partition: the pivot is arr[high], returns the pivot's final index.
int partition(int arr[], int low, int high) {
    int pivot = arr[high];
    int i = low - 1;

    if (showScanSteps) {
        cout << "Scan: low = " << low << ", high = " << high << ", pivot = " << pivot << endl;
    }

    for (int j = low; j < high; j++) {
        comparisons++;
        if (arr[j] <= pivot) {
            i++;
            swapInts(arr[i], arr[j]);
        }

        if (showScanSteps) {
            cout << "j = " << j << ", i = " << i << ": ";
            printArray(arr, arraySize);
            cout << endl;
        }
    }

    swapInts(arr[i + 1], arr[high]);
    return i + 1;
}

// Sorts arr[low..high] (both inclusive).
void quickSort(int arr[], int low, int high) {
    if (low < high) {
        int p = partition(arr, low, high);

        cout << "Partition of range " << low << " to " << high << endl;
        cout << "Array: ";
        printWithPivot(arr, arraySize, p);
        cout << endl;
        cout << "Pivot value: " << arr[p] << ", pivot index: " << p << endl;
        printRange("Left", low, p - 1);
        printRange("Right", p + 1, high);
        cout << endl;

        quickSort(arr, low, p - 1);     // pivot is excluded
        quickSort(arr, p + 1, high);    // pivot is excluded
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

// Runs quick sort on a fresh copy of one test array and checks the result.
void runTest(const string& label, const int source[], int n, bool showScan) {
    int arr[MAX_SIZE];
    copyArray(source, arr, n);
    comparisons = 0;
    arraySize = n;
    showScanSteps = showScan;

    cout << label << endl;
    cout << "Before: ";
    printArray(arr, n);
    cout << endl << endl;

    quickSort(arr, 0, n - 1);

    cout << "After: ";
    printArray(arr, n);
    cout << endl;
    cout << "Comparisons: " << comparisons << endl;
    cout << "Sorted: " << (isSorted(arr, n) ? "yes" : "NO") << endl;
    cout << "Same values: " << (sameFrequencies(source, arr, n) ? "yes" : "NO") << endl << endl;
}

int main() {
    int trace[] = {6, 2, 4, 5, 3};      // As per docx instructions given.
    runTest("Trace array: 6, 2, 4, 5, 3", trace, 5, true);

    int sortedTask[] = {1, 2, 3, 4, 5}; // As per docx instructions given.
    runTest("Sorted: 1, 2, 3, 4, 5", sortedTask, 5, false);

    int reversedTask[] = {5, 4, 3, 2, 1}; // As per docx instructions given.
    runTest("Reverse sorted: 5, 4, 3, 2, 1", reversedTask, 5, false);

    int equal[] = {3, 3, 3, 3, 3};      // As per docx instructions given.
    runTest("All equal: 3, 3, 3, 3, 3", equal, 5, false);

    int mixed[] = {6, 2, 4, 5, 1};      // As per docx instructions given.
    runTest("Mixed order: 6, 2, 4, 5, 1", mixed, 5, false);

    int sorted[] = {1, 2, 4, 5, 6};     // As per docx instructions given.
    runTest("Already sorted: 1, 2, 4, 5, 6", sorted, 5, false);

    int reversed[] = {6, 5, 4, 2, 1};   // As per docx instructions given.
    runTest("Reverse sorted: 6, 5, 4, 2, 1", reversed, 5, false);

    int repeated[] = {4, -1, 4, 2, -1}; // As per docx instructions given.
    runTest("Repeated and negative values: 4, -1, 4, 2, -1", repeated, 5, false);

    int single[] = {7};                 // As per docx instructions given.
    runTest("Single element: 7", single, 1, false);

    int empty[1] = {0};                 // As per docx instructions given.
    runTest("Empty array (n = 0)", empty, 0, false);

    return 0;
}