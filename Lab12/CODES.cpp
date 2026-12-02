#include <iostream>
#include <iomanip>
#include <string>
using namespace std;

// Lab 12 - Sorting Algorithms
// External assistance was used while preparing this code; all algorithms
// and counters should be understood and verified by the student.

void printArray(const int arr[], int n) {
    cout << "{";
    for (int i = 0; i < n; i++) {
        cout << arr[i];
        if (i < n - 1) cout << ", ";
    }
    cout << "}";
}

void bubbleSort(int arr[], int n, long long &comparisons, long long &swaps, bool show = true) {
    comparisons = 0;
    swaps = 0;
    if (show) cout << "\nNormal Bubble Sort:\n";

    for (int pass = 0; pass < n - 1; pass++) {
        for (int j = 0; j < n - 1 - pass; j++) {
            comparisons++;
            if (arr[j] > arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
                swaps++;
            }
        }
        if (show) {
            cout << "Pass " << pass + 1 << ": ";
            printArray(arr, n);
            cout << "\n";
        }
    }
}

void bubbleSortOptimized(int arr[], int n, long long &comparisons, long long &swaps, bool show = true) {
    comparisons = 0;
    swaps = 0;
    if (show) cout << "\nOptimized Bubble Sort:\n";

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
        if (show) {
            cout << "Pass " << pass + 1 << ": ";
            printArray(arr, n);
            cout << "\n";
        }
        if (!swapped) {
            if (show) cout << "No swaps in this pass; stopping early.\n";
            break;
        }
    }
}

void selectionSort(int arr[], int n, long long &comparisons, long long &swaps, bool show = true) {
    comparisons = 0;
    swaps = 0;
    if (show) cout << "\nSelection Sort:\n";

    for (int i = 0; i < n - 1; i++) {
        int minIndex = i;
        for (int j = i + 1; j < n; j++) {
            comparisons++;
            if (arr[j] < arr[minIndex]) minIndex = j;
        }
        if (minIndex != i) {
            int temp = arr[i];
            arr[i] = arr[minIndex];
            arr[minIndex] = temp;
            swaps++;
        }
        if (show) {
            cout << "Pass " << i + 1 << ": ";
            printArray(arr, n);
            cout << "\n";
        }
    }
}

void insertionSort(int arr[], int n, long long &comparisons, long long &shifts, bool show = true) {
    comparisons = 0;
    shifts = 0;
    if (show) cout << "\nInsertion Sort:\n";

    for (int i = 1; i < n; i++) {
        int key = arr[i];
        int j = i - 1;
        if (show) cout << "Key " << key << " (index " << i << "): ";
        bool firstShift = true;
        while (j >= 0) {
            comparisons++; // Count only arr[j] > key, not the index check.
            if (arr[j] > key) {
                if (show) {
                    if (!firstShift) cout << ", ";
                    cout << arr[j];
                    firstShift = false;
                }
                arr[j + 1] = arr[j];
                shifts++;
                j--;
            } else {
                break;
            }
        }
        arr[j + 1] = key;
        if (show) {
            if (firstShift) cout << "no values shifted";
            cout << " -> ";
            printArray(arr, n);
            cout << "\n";
        }
    }
}

int partition(int arr[], int low, int high, long long &comparisons, bool show = true) {
    int pivot = arr[high];
    int i = low - 1;
    if (show) {
        cout << "\nPartition: low=" << low << ", high=" << high
             << ", pivot=" << pivot << " (arr[" << high << "]), initial i=" << i << "\n";
    }

    for (int j = low; j <= high - 1; j++) {
        comparisons++; // Count arr[j] <= pivot only.
        if (show) cout << "  j=" << j << ": compare " << arr[j] << " <= " << pivot;
        if (arr[j] <= pivot) {
            i++;
            int temp = arr[i];
            arr[i] = arr[j];
            arr[j] = temp;
            if (show) cout << " (true), i becomes " << i << ", swap indices " << i << " and " << j;
        } else {
            if (show) cout << " (false), no swap";
        }
        if (show) cout << "\n";
    }

    int pivotIndex = i + 1;
    int temp = arr[pivotIndex];
    arr[pivotIndex] = arr[high];
    arr[high] = temp;

    if (show) {
        cout << "  Place pivot: swap indices " << pivotIndex << " and " << high << ".\n";
        cout << "  Pivot " << pivot << " is now at index " << pivotIndex << ".\n";
    }
    return pivotIndex;
}

void quickSortRecursive(int arr[], int low, int high, long long &comparisons,
                        int n, bool show) {
    if (low < high) {
        int p = partition(arr, low, high, comparisons, show);
        if (show) {
            cout << "  After partition: ";
            printArray(arr, n);
            cout << "\n  Pivot position: arr[" << p << "] = " << arr[p] << " [FIXED]\n";
            cout << "  Left recursive range: [" << low << ", " << p - 1 << "]\n";
            cout << "  Right recursive range: [" << p + 1 << ", " << high << "]\n";
        }
        quickSortRecursive(arr, low, p - 1, comparisons, n, show);
        quickSortRecursive(arr, p + 1, high, comparisons, n, show);
    }
}

void quickSort(int arr[], int low, int high, long long &comparisons, int n, bool show = true) {
    comparisons = 0;
    if (show) cout << "\nQuick Sort (Lomuto Partition):\n";
    quickSortRecursive(arr, low, high, comparisons, n, show);
}

bool isSorted(const int arr[], int n) {
    for (int i = 1; i < n; i++) if (arr[i - 1] > arr[i]) return false;
    return true;
}

// Frequency-preservation check without using sorting/library algorithms.
bool sameValues(const int original[], const int result[], int n) {
    for (int i = 0; i < n; i++) {
        int countOriginal = 0, countResult = 0;
        for (int j = 0; j < n; j++) {
            if (original[j] == original[i]) countOriginal++;
            if (result[j] == original[i]) countResult++;
        }
        if (countOriginal != countResult) return false;
    }
    return true;
}

void runOneCase(const string &name, const int input[], int n, bool detailed = false) {
    cout << "\n============================================================\n";
    cout << "TEST CASE: " << name << " | Input: ";
    printArray(input, n);
    cout << " | n=" << n << "\n";

    int *a = new int[n > 0 ? n : 1];
    long long c, s;

    for (int i = 0; i < n; i++) a[i] = input[i];
    bubbleSort(a, n, c, s, detailed);
    cout << "Normal Bubble:       "; printArray(a, n);
    cout << " | comparisons=" << c << ", swaps=" << s
         << " | sorted=" << (isSorted(a, n) ? "YES" : "NO")
         << " | frequencies=" << (sameValues(input, a, n) ? "OK" : "ERROR") << "\n";

    for (int i = 0; i < n; i++) a[i] = input[i];
    bubbleSortOptimized(a, n, c, s, detailed);
    cout << "Optimized Bubble:    "; printArray(a, n);
    cout << " | comparisons=" << c << ", swaps=" << s
         << " | sorted=" << (isSorted(a, n) ? "YES" : "NO")
         << " | frequencies=" << (sameValues(input, a, n) ? "OK" : "ERROR") << "\n";

    for (int i = 0; i < n; i++) a[i] = input[i];
    selectionSort(a, n, c, s, detailed);
    cout << "Selection:           "; printArray(a, n);
    cout << " | comparisons=" << c << ", swaps=" << s
         << " | sorted=" << (isSorted(a, n) ? "YES" : "NO")
         << " | frequencies=" << (sameValues(input, a, n) ? "OK" : "ERROR") << "\n";

    for (int i = 0; i < n; i++) a[i] = input[i];
    insertionSort(a, n, c, s, detailed);
    cout << "Insertion:           "; printArray(a, n);
    cout << " | comparisons=" << c << ", right shifts=" << s
         << " | sorted=" << (isSorted(a, n) ? "YES" : "NO")
         << " | frequencies=" << (sameValues(input, a, n) ? "OK" : "ERROR") << "\n";

    for (int i = 0; i < n; i++) a[i] = input[i];
    quickSort(a, 0, n - 1, c, n, detailed);
    cout << "Quick:               "; printArray(a, n);
    cout << " | comparisons=" << c
         << " | sorted=" << (isSorted(a, n) ? "YES" : "NO")
         << " | frequencies=" << (sameValues(input, a, n) ? "OK" : "ERROR") << "\n";

    delete[] a;
}

int main() {
    cout << "========== DSA LAB 12: SORTING ALGORITHMS ==========\n";

    int mixed[] = {6, 2, 4, 5, 1};
    int sorted[] = {1, 2, 4, 5, 6};
    int reverseSorted[] = {6, 5, 4, 2, 1};
    int repeatedNegative[] = {4, -1, 4, 2, -1};
    int nearlySorted[] = {1, 2, 4, 3, 5};
    int allEqual[] = {3, 3, 3, 3, 3};
    int single[] = {7};
    int emptyStorage[1] = {0}; // Valid allocated storage; logical length is zero.

    // Detailed traces for the main task examples.
    runOneCase("Mixed order - detailed task traces", mixed, 5, true);
    runOneCase("Already sorted - detailed early-stop trace", sorted, 5, true);

    // Remaining required testing inputs; summary output keeps the run readable.
    runOneCase("Reverse sorted", reverseSorted, 5, false);
    runOneCase("Repeated and negative values", repeatedNegative, 5, false);
    runOneCase("Nearly sorted (insertion task)", nearlySorted, 5, true);
    runOneCase("All equal (quick-sort task)", allEqual, 5, true);
    runOneCase("Single element", single, 1, true);
    runOneCase("Logical empty array", emptyStorage, 0, true);

    cout << "\n================ REQUIRED COMPARISON COUNTS ================\n";
    cout << "Counts for the three inputs requested in the lab notebook.\n";
    cout << left << setw(20) << "Algorithm" << setw(12) << "Mixed" << setw(12)
         << "Sorted" << setw(12) << "Reverse" << "\n";

    const int *cases[] = {mixed, sorted, reverseSorted};
    const char *names[] = {"Normal Bubble", "Optimized Bubble", "Selection", "Insertion", "Quick"};
    for (int alg = 0; alg < 5; alg++) {
        cout << left << setw(20) << names[alg];
        for (int k = 0; k < 3; k++) {
            int temp[5];
            for (int i = 0; i < 5; i++) temp[i] = cases[k][i];
            long long comp = 0, metric = 0;
            if (alg == 0) bubbleSort(temp, 5, comp, metric, false);
            else if (alg == 1) bubbleSortOptimized(temp, 5, comp, metric, false);
            else if (alg == 2) selectionSort(temp, 5, comp, metric, false);
            else if (alg == 3) insertionSort(temp, 5, comp, metric, false);
            else quickSort(temp, 0, 4, comp, 5, false);
            cout << left << setw(12) << comp;
        }
        cout << "\n";
    }

    cout << "\nAll test cases completed. Check that every sorted=YES and frequencies=OK.\n";
    return 0;
}
