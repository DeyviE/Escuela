#include "quickSort.h"
#include "../metrics.h"
#include "helpers.h"   // para instr_cmp_* e instr_swap


// ---------- PARTICIÓN INSTRUMENTADA ----------
static int partition_instr(int *arr, int low, int high) {
    int pivot = arr[high];
    int i = low - 1;

    for (int j = low; j < high; j++) {

        // Comparación instrumentada
        if (instr_cmp_lt(arr[j], pivot)) {
            i++;
            instr_swap(&arr[i], &arr[j]);
        }
    }

    instr_swap(&arr[i + 1], &arr[high]);
    return i + 1;
}


// ---------- RECURSIVO ----------
static void quickSortRec(int *arr, int low, int high) {
    if (low < high) {
        int p = partition_instr(arr, low, high);
        quickSortRec(arr, low, p - 1);
        quickSortRec(arr, p + 1, high);
    }
}


// ---------- FUNCIÓN PRINCIPAL ----------
void quickSort(int *arr, int n, Metrics *m) {

    // QuickSort NO es estable
    m->stable = 0;

    // Esto NO reinicia las métricas (eso lo hace main)
    if (n > 1)
        quickSortRec(arr, 0, n - 1);
}
