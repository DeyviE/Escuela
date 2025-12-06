#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "io.h"
#include "metrics.h"
#include "generators.h"
#include "utils.h"

#include "sorts/sort_interface.h"
#include "sorts/on2.h"         // insertion sort
#include "sorts/quickSort.h"   // quicksort
#include "sorts/linear.h"      // radix sort
#include "sorts/hybrid.h"      // introsort
#include "sorts/helpers.h"     // swap / compare instrumentado

#define CSV_PATH "../results/results.csv"

typedef struct {
    const char *name;
    sort_fn fn;
    int hasComparisons; // 0 para radix
} sort_desc_t;

sort_desc_t algorithms[] = {
    {"Insertion", insertion_sort, 1},
    {"QuickSort", quickSort, 1},
    {"Radix",     radixSort, 0},
    {"Introsort", introSort, 1},
};

int main(void) {
    FILE *csv = fopen(CSV_PATH, "w");
    if (!csv) {
        perror("No se pudo abrir results.csv");
        exit(1);
    }

    fprintf(csv, "Algoritmo,Tamaño,Distribución,Tiempo_ms,Comparaciones,Swaps,Estable\n");

    int sizes[] = {100,200,300,400,500,1000,2500,5000,7500};
    int nSizes = sizeof(sizes) / sizeof(int);

    DistributionType dists[] = {
        DIST_UNIFORME,
        DIST_ORDENADO,
        DIST_INVERSO,
        DIST_CASI_ORDENADO,
        DIST_DUPLICADOS
    };
    int nDists = sizeof(dists) / sizeof(int);

    int numAlgos = sizeof(algorithms) / sizeof(sort_desc_t);

    for (int a = 0; a < numAlgos; a++) {
        for (int s = 0; s < nSizes; s++) {
            for (int d = 0; d < nDists; d++) {

                int n = sizes[s];

                // generar arreglo
                int *arr = generate_numbers(n, d);
                int *original = malloc(sizeof(int) * n);
                memcpy(original, arr, sizeof(int) * n);

                metrics_t m = metrics_create();

                instr_comparisons = 0;
                instr_swaps = 0;

                metrics_start(&m);
                algorithms[a].fn(arr, n, &m);
                metrics_stop(&m);

                m.comparisons = algorithms[a].hasComparisons ? instr_comparisons : 0;
                m.swaps       = instr_swaps;

                // VERIFICACIÓN REAL DE ESTABILIDAD
                m.stable = check_stability(original, arr, n) ? 1 : 0;

                // Sobrescribir estabilidad para algoritmos inestables por diseño
                if (strcmp(algorithms[a].name, "QuickSort") == 0 ||
                    strcmp(algorithms[a].name, "Introsort") == 0) {
                    m.stable = 0;
                }
                // Guardar en CSV
                fprintf(csv, "%s,%d,%s,%.3f,%s,%lu,%s\n",
                        algorithms[a].name,
                        n,
                        dist_to_string(d),
                        m.time_ms,
                        algorithms[a].hasComparisons ? long_to_str(m.comparisons) : "NA",
                        m.swaps,
                        m.stable ? "SI" : "NO"
                );

                free(original);
                free(arr);
            }
        }
    }

    fclose(csv);
    printf(">> Resultados generados en %s\n", CSV_PATH);
    return 0;
}