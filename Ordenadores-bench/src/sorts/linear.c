#include "linear.h"
#include "../metrics.h"

static int getMax(int *arr, int n, Metrics *m) {
    int max = arr[0];
    for (int i = 1; i < n; i++) {
        m->comparisons++;  // tecnicamente solo para max
        if (arr[i] > max)
            max = arr[i];
    }
    return max;
}

static void countingSortDigit(int *arr, int n, int exp, Metrics *m) {
    int output[n];
    int count[10] = {0};

    for (int i = 0; i < n; i++) {
        int digit = (arr[i] / exp) % 10;
        count[digit]++;
        m->swaps++;  // movimiento
    }

    for (int i = 1; i < 10; i++)
        count[i] += count[i - 1];

    for (int i = n - 1; i >= 0; i--) {
        int digit = (arr[i] / exp) % 10;
        output[count[digit] - 1] = arr[i];
        count[digit]--;
        m->swaps++;
    }

    for (int i = 0; i < n; i++) {
        arr[i] = output[i];
        m->swaps++;
    }
}

void radixSort(int *arr, int n, Metrics *m) {
    metrics_reset(m);
    metrics_start(m);

    m->stable = 1;
    m->comparisons = 0; // para marcar NA en impresión podrías usar -1

    int max = getMax(arr, n, m);

    for (int exp = 1; max / exp > 0; exp *= 10)
        countingSortDigit(arr, n, exp, m);

    metrics_stop(m);
}