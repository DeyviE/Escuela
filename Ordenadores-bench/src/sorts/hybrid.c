#include <math.h>
#include "helpers.h"
#include "hybrid.h"

#define INSERTION_THRESHOLD 16
#define FACTOR 100000
#define VALUE(x) ((x) / FACTOR)

/* Usar directamente las funciones instrumentadas definidas en helpers.c.
   helpers.c ya aplica VALUE() internamente, así que aquí pasamos los
   elementos tal cual (codificados). */
#define CMP_LT(a,b) instr_cmp_lt((a),(b))
#define CMP_LE(a,b) instr_cmp_le((a),(b))
#define CMP_GT(a,b) instr_cmp_gt((a),(b))
#define SWAP(a,b)   instr_swap((a),(b))

/* INSERTION SORT (instrumentado).
   Contamos desplazamientos como "movimientos" incrementando instr_swaps. */
static void insertionSort(int *arr, int n) {
    for (int i = 1; i < n; i++) {
        int key = arr[i];
        int j = i - 1;

        /* Desplazar elementos mayores que key */
        while (j >= 0 && CMP_GT(arr[j], key)) {
            arr[j + 1] = arr[j];    /* shift */
            instr_swaps++;          /* contamos movimiento */
            j--;
        }

        arr[j + 1] = key;
        instr_swaps++;              /* movimiento de inserción */
    }
}

/* HEAPSORT (instrumentado) */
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
    if (n <= 1) return;

    for (int i = n / 2 - 1; i >= 0; i--)
        heapify(arr, n, i);

    for (int i = n - 1; i > 0; i--) {
        SWAP(&arr[0], &arr[i]);
        heapify(arr, i, 0);
    }
}

/* MEDIAN OF THREE (instrumentado) */
static int median3(int *arr, int a, int b, int c) {
    if (CMP_LT(arr[b], arr[a])) SWAP(&arr[a], &arr[b]);
    if (CMP_LT(arr[c], arr[b])) SWAP(&arr[b], &arr[c]);
    if (CMP_LT(arr[b], arr[a])) SWAP(&arr[a], &arr[b]);
    return arr[b];   /* pivot codificado completo */
}

/* PARTITION usando comparadores instrumentados (dos índices) */
static int partition_instr(int *arr, int n) {
    int pivot = median3(arr, 0, n/2, n-1);

    int i = 0;
    int j = n - 1;

    while (i <= j) {
        /* avanzar i mientras arr[i] < pivot */
        while (i <= j && CMP_LT(arr[i], pivot)) i++;
        /* retroceder j mientras arr[j] > pivot */
        while (i <= j && CMP_GT(arr[j], pivot)) j--;

        if (i <= j) {
            SWAP(&arr[i], &arr[j]);
            i++;
            j--;
        }
    }

    return i; /* índice de corte: [0..i-1] y [i..n-1] */
}

/* INTROSORT recursivo (instrumentado) */
static void introSortRec(int *arr, int n, int depthLimit) {
    if (n <= 1) return;

    if (n < INSERTION_THRESHOLD) {
        insertionSort(arr, n);
        return;
    }

    if (depthLimit == 0) {
        heapSort(arr, n);
        return;
    }

    int cut = partition_instr(arr, n);

    /* ordenar izquierda y derecha recursivamente */
    introSortRec(arr, cut, depthLimit - 1);
    introSortRec(arr + cut, n - cut, depthLimit - 1);
}

/* FUNCIÓN PRINCIPAL */
void introSort(int *arr, int n, metrics_t *m) {
    /* Marca el algoritmo como inestable por diseño.
       main sobrescribirá con el resultado de check_stability().
       Esto es opcional, pero explícito. */
    if (m) m->stable = 0;

    if (n <= 1) return;

    /* Nota: main() se encarga de reiniciar instr_comparisons/instr_swaps
       antes de llamar al algoritmo y de medir tiempo. Aquí no tocamos eso. */
    int depthLimit = 2 * (int)log2(n > 1 ? n : 2);

    introSortRec(arr, n, depthLimit);
}