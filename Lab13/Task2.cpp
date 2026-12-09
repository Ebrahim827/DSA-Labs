#include <iostream>
#include <vector>
#include <algorithm>
#include <cstdint>
#include <climits>
#include <ctime>
#include <iomanip>
#include <random>
#include <string>
using namespace std;

// ---------------- DISPLAY FUNCTIONS ----------------

void display(vector<int>& arr) {
    for (int x : arr)
        cout << x << " ";
    cout << endl;
}

bool isSorted(vector<int>& arr) {
    for (int i = 1; i < (int)arr.size(); i++) {
        if (arr[i - 1] > arr[i])
            return false;
    }
    return true;
}

void printCheck(string name, bool result) {
    cout << name << ": " << (result ? "PASS" : "FAIL") << endl;
}

// ---------------- BASE-10 RADIX SORT ----------------

// Stable counting sort on one decimal digit
void countingByDigit(vector<uint64_t>& arr,
                     uint64_t exp, int base) {

    int n = arr.size();

    vector<uint64_t> output(n);
    vector<int> count(base, 0);

    // Count digit occurrences
    for (int i = 0; i < n; i++) {
        int digit = (arr[i] / exp) % base;
        count[digit]++;
    }

    // Prefix sums
    for (int i = 1; i < base; i++)
        count[i] += count[i - 1];

    // Stable placement
    for (int i = n - 1; i >= 0; i--) {
        int digit = (arr[i] / exp) % base;
        output[--count[digit]] = arr[i];
    }

    arr = output;
}

// Radix sort for non-negative unsigned values
int radixUnsigned(vector<uint64_t>& arr,
                  bool showPasses, string label) {

    if (arr.empty())
        return 0;

    uint64_t maxVal = *max_element(arr.begin(), arr.end());

    int passes = 0;

    for (uint64_t exp = 1; maxVal / exp > 0; exp *= 10) {

        countingByDigit(arr, exp, 10);
        passes++;

        if (showPasses) {
            cout << label << " - Pass " << passes << ": ";
            for (uint64_t x : arr)
                cout << x << " ";
            cout << endl;
        }
    }

    return passes;
}

// Base-10 radix sort supporting negative integers
int radixSortBase10(vector<int>& arr, bool showPasses = false) {

    vector<uint64_t> negative;
    vector<uint64_t> positive;

    // Separate negative and non-negative values
    for (int x : arr) {

        if (x < 0)
            negative.push_back(-(int64_t)x);
        else
            positive.push_back(x);
    }

    cout << "\nSorting negative magnitudes:\n";

    int passes = radixUnsigned(
        negative, showPasses, "Negative");

    cout << "\nSorting non-negative values:\n";

    passes += radixUnsigned(
        positive, showPasses, "Positive");

    int index = 0;

    // Reverse negative magnitudes to restore signed order
    for (int i = (int)negative.size() - 1; i >= 0; i--)
        arr[index++] = -(int64_t)negative[i];

    // Append sorted non-negative values
    for (uint64_t x : positive)
        arr[index++] = (int)x;

    return passes;
}

// ---------------- BASE-256 RADIX SORT ----------------

struct KeyValue {
    uint32_t key;
    int value;
};

// Stable counting sort for one byte
void countingByByte(vector<KeyValue>& arr, int shift) {

    int n = arr.size();

    vector<KeyValue> output(n);
    vector<int> count(256, 0);

    // Extract the selected byte
    for (int i = 0; i < n; i++) {
        int byte = (arr[i].key >> shift) & 255;
        count[byte]++;
    }

    // Prefix sums
    for (int i = 1; i < 256; i++)
        count[i] += count[i - 1];

    // Stable placement
    for (int i = n - 1; i >= 0; i--) {
        int byte = (arr[i].key >> shift) & 255;
        output[--count[byte]] = arr[i];
    }

    arr = output;
}

// Base-256 radix sort for signed 32-bit integers
int radixSortBase256(vector<int>& arr) {

    static_assert(sizeof(int) == 4,
                  "This implementation requires 32-bit int.");

    vector<KeyValue> data;

    for (int x : arr) {

        uint32_t key =
            static_cast<uint32_t>(x) ^ 0x80000000u;

        data.push_back({key, x});
    }

    // Exactly four byte passes
    for (int shift = 0; shift < 32; shift += 8)
        countingByByte(data, shift);

    // Restore original signed integer values
    for (int i = 0; i < (int)arr.size(); i++)
        arr[i] = data[i].value;

    return 4;
}

// ---------------- QUICK SORT ----------------

int partitionArray(vector<int>& arr, int low,
                   int high, long long& passes) {

    int pivot = arr[high];
    int i = low - 1;

    for (int j = low; j < high; j++) {

        if (arr[j] <= pivot) {
            i++;
            swap(arr[i], arr[j]);
        }
    }

    swap(arr[i + 1], arr[high]);

    passes++;
    return i + 1;
}

void quickSort(vector<int>& arr, int low,
               int high, long long& passes) {

    if (low < high) {

        int pi = partitionArray(arr, low, high, passes);

        quickSort(arr, low, pi - 1, passes);
        quickSort(arr, pi + 1, high, passes);
    }
}

// ---------------- DATE SORTING ----------------

struct Date {
    int d, m, y;
};

void displayDates(vector<Date>& dates) {

    for (Date x : dates) {
        cout << setfill('0')
             << setw(2) << x.d << "/"
             << setw(2) << x.m << "/"
             << setw(4) << x.y << "  ";
    }

    cout << setfill(' ') << endl;
}

// Stable counting sort for a selected date field
void countingSortDate(vector<Date>& dates, int type) {

    int n = dates.size();

    if (n <= 1)
        return;

    auto getKey = [type](Date x) {
        if (type == 0) return x.d;
        if (type == 1) return x.m;
        return x.y;
    };

    int minVal = getKey(dates[0]);
    int maxVal = minVal;

    for (Date x : dates) {
        minVal = min(minVal, getKey(x));
        maxVal = max(maxVal, getKey(x));
    }

    int k = maxVal - minVal + 1;

    vector<int> count(k, 0);
    vector<Date> output(n);

    for (Date x : dates)
        count[getKey(x) - minVal]++;

    for (int i = 1; i < k; i++)
        count[i] += count[i - 1];

    // Stable right-to-left placement
    for (int i = n - 1; i >= 0; i--) {

        int key = getKey(dates[i]) - minVal;

        output[--count[key]] = dates[i];
    }

    dates = output;
}

// Check chronological date order
bool isSortedDates(vector<Date>& dates) {

    for (int i = 1; i < (int)dates.size(); i++) {

        Date a = dates[i - 1];
        Date b = dates[i];

        if (a.y > b.y)
            return false;

        if (a.y == b.y && a.m > b.m)
            return false;

        if (a.y == b.y && a.m == b.m && a.d > b.d)
            return false;
    }

    return true;
}

// ---------------- MAIN FUNCTION ----------------

int main() {

    cout << "========== TASK 2: RADIX SORT ==========\n";

    // -------- BASE-10 NEGATIVE NUMBER TEST --------

    cout << "\n========== BASE-10 RADIX SORT ==========\n";

    vector<int> test = {
        170, -45, 75, -90, 802,
        24, -2, 66, 0
    };

    cout << "Original array:\n";
    display(test);

    int base10Passes = radixSortBase10(test, true);

    cout << "\nSorted array:\n";
    display(test);

    printCheck("Base-10 verification", isSorted(test));

    cout << "Total decimal digit passes: "
         << base10Passes << endl;

    // -------- 32-BIT EDGE CASE TEST --------

    cout << "\n========== 32-BIT INTEGER TEST ==========\n";

    vector<int> extreme = {
        INT_MAX, -1, 0, INT_MIN, 100,
        -100, 256, -256
    };

    cout << "Original array:\n";
    display(extreme);

    radixSortBase10(extreme);

    cout << "Base-10 sorted array:\n";
    display(extreme);

    printCheck("32-bit Base-10 verification",
               isSorted(extreme));

    // -------- BASE-256 TEST --------

    cout << "\n========== BASE-256 RADIX SORT ==========\n";

    vector<int> byteTest = {
        170, -45, 75, -90, 802,
        24, -2, 66, 0
    };

    cout << "Original array:\n";
    display(byteTest);

    int base256Passes = radixSortBase256(byteTest);

    cout << "Sorted array:\n";
    display(byteTest);

    printCheck("Base-256 verification",
               isSorted(byteTest));

    cout << "Total byte passes: "
         << base256Passes << endl;

    // -------- DATE SORTING --------

    cout << "\n========== DATE SORTING ==========\n";

    vector<Date> dates = {
        {12, 5, 2024}, {3, 1, 2023}, {25, 12, 2025},
        {7, 8, 2024}, {19, 3, 2023}, {1, 1, 2025},
        {30, 6, 2024}, {14, 2, 2023}, {9, 11, 2025},
        {22, 4, 2024}, {5, 7, 2023}, {18, 9, 2025},
        {11, 3, 2024}, {27, 10, 2023}, {2, 12, 2024}
    };

    cout << "Original dates:\n";
    displayDates(dates);

    // LSD order: day, month, then year
    countingSortDate(dates, 0);
    cout << "\nAfter sorting by day:\n";
    displayDates(dates);

    countingSortDate(dates, 1);
    cout << "\nAfter sorting by month:\n";
    displayDates(dates);

    countingSortDate(dates, 2);
    cout << "\nAfter sorting by year:\n";
    displayDates(dates);

    printCheck("Date sorting verification",
               isSortedDates(dates));

    // -------- PERFORMANCE COMPARISON --------

    cout << "\n========== PERFORMANCE COMPARISON ==========\n";

    const int N = 100000;

    vector<int> original(N);

    mt19937 rng(42);
    uniform_int_distribution<int> distribution(
        INT_MIN, INT_MAX);

    for (int i = 0; i < N; i++)
        original[i] = distribution(rng);

    vector<int> base10 = original;
    vector<int> base256 = original;
    vector<int> quick = original;

    // Base-10 timing
    clock_t start = clock();

    int decimalPasses = radixSortBase10(base10);

    clock_t finish = clock();

    double time10 =
        1000.0 * (finish - start) / CLOCKS_PER_SEC;

    // Base-256 timing
    start = clock();

    int bytePasses = radixSortBase256(base256);

    finish = clock();

    double time256 =
        1000.0 * (finish - start) / CLOCKS_PER_SEC;

    // Quick Sort timing
    long long quickPasses = 0;

    start = clock();

    quickSort(quick, 0, N - 1, quickPasses);

    finish = clock();

    double quickTime =
        1000.0 * (finish - start) / CLOCKS_PER_SEC;

    // Comparison table
    cout << "\nResults for " << N << " integers:\n\n";

    cout << left << setw(18) << "Algorithm"
         << setw(18) << "Passes"
         << "Time (ms)" << endl;

    cout << left << setw(18) << "Base-10"
         << setw(18) << decimalPasses
         << time10 << endl;

    cout << left << setw(18) << "Base-256"
         << setw(18) << bytePasses
         << time256 << endl;

    cout << left << setw(18) << "Quick Sort"
         << setw(18) << quickPasses
         << quickTime << endl;

    // Final verification
    cout << "\n========== FINAL VERIFICATION ==========\n";

    printCheck("Base-10", isSorted(base10));
    printCheck("Base-256", isSorted(base256));
    printCheck("Quick Sort", isSorted(quick));

    return 0;
}
