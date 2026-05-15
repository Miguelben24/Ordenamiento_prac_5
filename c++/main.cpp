#include <iostream>
#include <vector>
#include <chrono>
#include <algorithm>
#include <random>
using namespace std;
using namespace chrono;

// ── Bubble Sort ──────────────────────────────────────────────────────────────
long long bubbleSort(vector<int> arr) {
    long long comps = 0;
    int n = arr.size();
    for (int i = 0; i < n - 1; i++)
        for (int j = 0; j < n - i - 1; j++) {
            comps++;
            if (arr[j] > arr[j + 1]) swap(arr[j], arr[j + 1]);
        }
    return comps;
}

// ── Insertion Sort ───────────────────────────────────────────────────────────
long long insertionSort(vector<int> arr) {
    long long comps = 0;
    int n = arr.size();
    for (int i = 1; i < n; i++) {
        int key = arr[i], j = i - 1;
        while (j >= 0 && (++comps) && arr[j] > key) {
            arr[j + 1] = arr[j]; j--;
        }
        arr[j + 1] = key;
    }
    return comps;
}

// ── Merge Sort ───────────────────────────────────────────────────────────────
long long mergeComps = 0;

void merge(vector<int>& arr, int l, int m, int r) {
    vector<int> L(arr.begin() + l, arr.begin() + m + 1);
    vector<int> R(arr.begin() + m + 1, arr.begin() + r + 1);
    int i = 0, j = 0, k = l;
    while (i < (int)L.size() && j < (int)R.size()) {
        mergeComps++;
        if (L[i] <= R[j]) arr[k++] = L[i++];
        else               arr[k++] = R[j++];
    }
    while (i < (int)L.size()) arr[k++] = L[i++];
    while (j < (int)R.size()) arr[k++] = R[j++];
}

void mergeSortH(vector<int>& arr, int l, int r) {
    if (l < r) {
        int m = l + (r - l) / 2;
        mergeSortH(arr, l, m);
        mergeSortH(arr, m + 1, r);
        merge(arr, l, m, r);
    }
}

long long mergeSort(vector<int> arr) {
    mergeComps = 0;
    mergeSortH(arr, 0, (int)arr.size() - 1);
    return mergeComps;
}

// ── Quick Sort ───────────────────────────────────────────────────────────────
long long quickComps = 0;

int partition(vector<int>& arr, int low, int high) {
    int pivot = arr[high], i = low - 1;
    for (int j = low; j < high; j++) {
        quickComps++;
        if (arr[j] <= pivot) swap(arr[++i], arr[j]);
    }
    swap(arr[i + 1], arr[high]);
    return i + 1;
}

void quickSortH(vector<int>& arr, int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);
        quickSortH(arr, low, pi - 1);
        quickSortH(arr, pi + 1, high);
    }
}

long long quickSort(vector<int> arr) {
    quickComps = 0;
    quickSortH(arr, 0, (int)arr.size() - 1);
    return quickComps;
}

// ── Medicion ─────────────────────────────────────────────────────────────────
void medir(const string& nombre, const string& tipo,
           vector<int> arr, long long (*f)(vector<int>)) {
    auto t0   = high_resolution_clock::now();
    long long c = f(arr);
    auto t1   = high_resolution_clock::now();
    double ms = duration<double, milli>(t1 - t0).count();
    cout << nombre << " | " << tipo
         << " | Tiempo: " << ms << " ms"
         << " | Comparaciones: " << c << "\n";
}

int main() {
    const int N = 1000;
    vector<int> ord(N), inv(N), ale(N);

    iota(ord.begin(), ord.end(), 1);
    iota(inv.begin(), inv.end(), 1);
    reverse(inv.begin(), inv.end());
    ale = ord;
    shuffle(ale.begin(), ale.end(), mt19937(42));

    for (auto& [tipo, datos] : vector<pair<string, vector<int>>>{
        {"Aleatoria", ale}, {"Ordenada", ord}, {"Inversa", inv}}) {
        medir("Bubble Sort",    tipo, datos, bubbleSort);
        medir("Insertion Sort", tipo, datos, insertionSort);
        medir("Merge Sort",     tipo, datos, mergeSort);
        medir("Quick Sort",     tipo, datos, quickSort);
        cout << "---\n";
    }
    return 0;
}
