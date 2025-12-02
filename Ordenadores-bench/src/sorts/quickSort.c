#include "quickSort.h"
#include "../metrics.h"

#define FACTOR 100000
#define VALUE(x) ((x) / FACTOR)

static inline void swap(int *a, int *b, Metrics *m) {
    int tmp = *a;
    *a = *b;
    *b = tmp;
    m->swaps++;
}

static int partition(int *arr, int low, int high, Metrics *m) {
    int pivot = arr[high];
    int pivotValue = VALUE(pivot);
    int i = low - 1;

    for (int j = low; j < high; j++) {
        m->comparisons++;

        if (VALUE(arr[j]) < pivotValue) {
            i++;
            swap(&arr[i], &arr[j], m);
        }
    }

    swap(&arr[i + 1], &arr[high], m);
    return i + 1;
}

static void quickSortRec(int *arr, int low, int high, Metrics *m) {
    if (low < high) {
        int p = partition(arr, low, high, m);
        quickSortRec(arr, low, p - 1, m);
        quickSortRec(arr, p + 1, high, m);
    }
}

void quickSort(int *arr, int n, Metrics *m) {
    metrics_reset(m);
    metrics_start(m);

    // QuickSort es NO estable
    m->stable = 0;

    quickSortRec(arr, 0, n - 1, m);

    metrics_stop(m);
}