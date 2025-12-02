#include <math.h>
#include "helpers.h"
#include "hybrid.h"

#define INSERTION_THRESHOLD 16
#define FACTOR 100000
#define VALUE(x) ((x) / FACTOR)

// Macros para usar métricas externas (pero comparando solo VALUE)
#define CMP_LT(a,b) instr_cmp_lt(VALUE(a), VALUE(b))
#define CMP_GT(a,b) instr_cmp_gt(VALUE(a), VALUE(b))
#define SWAP(a,b)   instr_swap(a,b)


// ---------- INSERTION SORT ----------
static void insertionSort(int *arr, int n) {
    for (int i = 1; i < n; i++) {
        int key = arr[i];
        int j = i - 1;

        while (j >= 0 && CMP_GT(arr[j], key)) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}


// ---------- HEAPSORT ----------
static void heapify(int *arr, int n, int i) {
    int largest = i;
    int l = 2 * i + 1;
    int r = 2 * i + 2;

    if (l < n && CMP_LT(arr[largest], arr[l]))
        largest = l;

    if (r < n && CMP_LT(arr[largest], arr[r]))
        largest = r;

    if (largest != i) {
        SWAP(&arr[i], &arr[largest]);
        heapify(arr, n, largest);
    }
}

static void heapSort(int *arr, int n) {
    for (int i = n / 2 - 1; i >= 0; i--)
        heapify(arr, n, i);

    for (int i = n - 1; i > 0; i--) {
        SWAP(&arr[0], &arr[i]);
        heapify(arr, i, 0);
    }
}


// ------- MEDIAN OF THREE -------
static int median3(int *arr, int a, int b, int c) {
    if (CMP_LT(arr[b], arr[a])) SWAP(&arr[a], &arr[b]);
    if (CMP_LT(arr[c], arr[b])) SWAP(&arr[b], &arr[c]);
    if (CMP_LT(arr[b], arr[a])) SWAP(&arr[a], &arr[b]);
    return arr[b];   // devuelve el pivot real (codificado)
}


// ------- INTROSORT RECURSIVO -------
static void introSortRec(int *arr, int n, int depthLimit) {
    if (n <= 1)
        return;

    if (n < INSERTION_THRESHOLD) {
        insertionSort(arr, n);
        return;
    }

    if (depthLimit == 0) {
        heapSort(arr, n);
        return;
    }

    // Mejor pivot
    int pivot = median3(arr, 0, n / 2, n - 1);
    int pivotValue = VALUE(pivot);

    int i = 0, j = n - 1;

    while (i <= j) {
        while (VALUE(arr[i]) < pivotValue) i++;
        while (VALUE(arr[j]) > pivotValue) j--;

        if (i <= j) {
            SWAP(&arr[i], &arr[j]);
            i++;
            j--;
        }
    }

    introSortRec(arr, j + 1, depthLimit - 1);
    introSortRec(arr + i, n - i, depthLimit - 1);
}


// ---------- FUNCIÓN PRINCIPAL ----------
void introSort(int *arr, int n, metrics_t *m) {
    (void)m; // métricas manejadas por helpers

    if (n <= 1) return;

    int depthLimit = 2 * (int)log2(n);

    introSortRec(arr, n, depthLimit);
}
