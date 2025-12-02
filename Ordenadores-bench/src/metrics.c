#include "metrics.h"
#include <stdio.h>

void metrics_print(const Metrics* m) {
    if (!m) return;

    printf("\n--- METRICAS DEL ALGORITMO ---\n");
    printf("Tiempo (ms): %.3f\n", m->time_ms);

    // Si no se han usado comparaciones (p.ej. Radix), el valor puede ser 0.
    // Si quieres marcar "NA" explícitamente, pon comparisons = (unsigned long)-1.
    if (m->comparisons == (unsigned long)-1)
        printf("Comparaciones: NA\n");
    else
        printf("Comparaciones: %lu\n", m->comparisons);

    printf("Swaps/Moves: %lu\n", m->swaps);

    if (m->stable == -1)
        printf("Estabilidad: No evaluada\n");
    else
        printf("Estabilidad: %s\n", m->stable ? "SI" : "NO");
}