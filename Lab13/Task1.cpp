#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <iomanip>
using namespace std;

struct Student {
    int id;
    int marks;
};

// Display student records
void display(Student arr[], int n) {
    for (int i = 0; i < n; i++) {
        cout << "(" << arr[i].id << ", " << arr[i].marks << ") ";
    }
    cout << endl;
}

// Stable Counting Sort supporting negative marks
void countingSort(Student arr[], int n, bool showCounts = false) {

    if (n <= 1) {
        cout << "No sorting needed.\n";
        return;
    }

    int minVal = arr[0].marks;
    int maxVal = arr[0].marks;

    // Find minimum and maximum marks
    for (int i = 1; i < n; i++) {
        if (arr[i].marks < minVal)
            minVal = arr[i].marks;

        if (arr[i].marks > maxVal)
            maxVal = arr[i].marks;
    }

    int k = maxVal - minVal + 1;

    if (k > n * 10)
        cout << "Warning: Large key range compared to n. "
             << "Counting sort may waste memory.\n";

    vector<int> count(k, 0);
    vector<Student> output(n);

    // Count occurrences
    for (int i = 0; i < n; i++)
        count[arr[i].marks - minVal]++;

    if (showCounts) {
        cout << "\nCount array before prefix sums:\n";
        for (int i = 0; i < k; i++)
            cout << count[i] << " ";
        cout << endl;
    }

    // Calculate prefix sums
    for (int i = 1; i < k; i++)
        count[i] += count[i - 1];

    if (showCounts) {
        cout << "\nCount array after prefix sums:\n";
        for (int i = 0; i < k; i++)
            cout << count[i] << " ";
        cout << endl;
    }

    // Traverse right to left to maintain stability
    for (int i = n - 1; i >= 0; i--) {
        int index = arr[i].marks - minVal;
        output[--count[index]] = arr[i];
    }

    // Copy sorted records back
    for (int i = 0; i < n; i++)
        arr[i] = output[i];
}

// Stable Insertion Sort for benchmarking
void insertionSort(Student arr[], int n) {

    for (int i = 1; i < n; i++) {
        Student key = arr[i];
        int j = i - 1;

        while (j >= 0 && arr[j].marks > key.marks) {
            arr[j + 1] = arr[j];
            j--;
        }

        arr[j + 1] = key;
    }
}

// Check whether records are sorted
bool isSorted(Student arr[], int n) {
    for (int i = 1; i < n; i++) {
        if (arr[i - 1].marks > arr[i].marks)
            return false;
    }
    return true;
}

int main() {

    srand(time(0));

    // ---------------- TASK 1: MAIN TEST ----------------

    cout << "========== TASK 1: COUNTING SORT ==========\n";

    Student students[] = {
        {101, 45}, {102, -10}, {103, 75}, {104, 20},
        {105, 45}, {106, -30}, {107, 100}, {108, 0},
        {109, 20}, {110, 60}, {111, -10}, {112, 90},
        {113, 35}, {114, 75}, {115, 10}, {116, -30},
        {117, 50}, {118, 20}, {119, 45}, {120, 5}
    };

    int n = sizeof(students) / sizeof(students[0]);

    cout << "\nOriginal student records:\n";
    display(students, n);

    countingSort(students, n, true);

    cout << "\nSorted student records:\n";
    display(students, n);

    cout << "Sorting verification: "
         << (isSorted(students, n) ? "PASS" : "FAIL")
         << endl;

    // ---------------- STABILITY TEST ----------------

    cout << "\n========== STABILITY TEST ==========\n";

    Student stableTest[] = {
        {201, 80}, {202, 60}, {203, 80},
        {204, 40}, {205, 80}, {206, 60},
        {207, 80}, {208, 80}
    };

    int s = sizeof(stableTest) / sizeof(stableTest[0]);

    cout << "Before sorting:\n";
    display(stableTest, s);

    countingSort(stableTest, s);

    cout << "After sorting:\n";
    display(stableTest, s);

    cout << "IDs with marks 80: ";
    for (int i = 0; i < s; i++) {
        if (stableTest[i].marks == 80)
            cout << stableTest[i].id << " ";
    }
    cout << "\nExpected original order: 201 203 205 207 208\n";

    // ---------------- EDGE CASES ----------------

    cout << "\n========== EDGE CASES ==========\n";

    // Empty array
    Student empty[1];
    cout << "Empty array: ";
    countingSort(empty, 0);
    cout << "PASS\n";

    // Single element
    Student single[] = {{301, -25}};
    countingSort(single, 1);
    cout << "Single element: ";
    display(single, 1);
    cout << (isSorted(single, 1) ? "PASS\n" : "FAIL\n");

    // All elements equal
    Student equal[] = {
        {401, 50}, {402, 50}, {403, 50}, {404, 50}
    };

    countingSort(equal, 4);
    cout << "All elements equal: ";
    display(equal, 4);
    cout << (isSorted(equal, 4) ? "PASS\n" : "FAIL\n");

    // Very large key range
    Student largeRange[] = {
        {501, -1000000}, {502, 500},
        {503, 1000000}, {504, -500}
    };

    countingSort(largeRange, 4);
    cout << "Large range result: ";
    display(largeRange, 4);
    cout << (isSorted(largeRange, 4) ? "PASS\n" : "FAIL\n");

    // ---------------- BENCHMARK ----------------

    cout << "\n========== PERFORMANCE COMPARISON ==========\n";

    cout << left << setw(15) << "Records"
         << setw(22) << "Counting Sort (ms)"
         << "Insertion Sort (ms)" << endl;

    int sizes[] = {1000, 10000, 100000};

    for (int size : sizes) {

        vector<Student> original(size);
        vector<Student> countingData(size);
        vector<Student> insertionData(size);

        // Generate random marks between -50 and 150
        for (int i = 0; i < size; i++) {
            original[i] = {i + 1, rand() % 201 - 50};
        }

        countingData = original;
        insertionData = original;

        clock_t start = clock();
        countingSort(countingData.data(), size);
        clock_t end = clock();

        double countingTime =
            1000.0 * (end - start) / CLOCKS_PER_SEC;

        start = clock();
        insertionSort(insertionData.data(), size);
        end = clock();

        double insertionTime =
            1000.0 * (end - start) / CLOCKS_PER_SEC;

        cout << left << setw(15) << size
             << setw(22) << fixed << setprecision(3)
             << countingTime << insertionTime << endl;

        cout << "Counting Sort: "
             << (isSorted(countingData.data(), size) ? "PASS" : "FAIL")
             << " | Insertion Sort: "
             << (isSorted(insertionData.data(), size) ? "PASS" : "FAIL")
             << endl;
    }

    return 0;
}
