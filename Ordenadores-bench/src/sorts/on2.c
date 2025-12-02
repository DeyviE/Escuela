#include "on2.h"
#include "helpers.h"     // para instr_cmp_gt, instr_cmp_lt, instr_swap
#include "../metrics.h"     // para Metrics

void insertion_sort(int *arr, int n, Metrics *m) {
    if (!arr || n <= 1) {
        if (m) m->stable = 1;
        return;
    }

    // Insertion sort es estable por naturaleza
    if (m) m->stable = 1;

    for (int i = 1; i < n; i++) {
        int key = arr[i];
        int j = i - 1;

        // Comparación instrumentada: a > key
        while (j >= 0 && instr_cmp_gt(arr[j], key)) {
            arr[j + 1] = arr[j];

            if (m) m->swaps++;     // movimiento (no swap real, pero cuenta como operación)

            j--;
        }

        arr[j + 1] = key;

        if (m) m->swaps++;         // operación de inserción
    }
}
