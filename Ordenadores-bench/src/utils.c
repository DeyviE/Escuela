#include "utils.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "generators.h"  // Para DistributionType

// Convierte long a char*, usado en CSV
const char* long_to_str(long v) {
    static char buf[32];
    snprintf(buf, sizeof(buf), "%ld", v);
    return buf;
}

// Copia un arreglo
int* copy_array(const int *src, int n) {
    int *dst = (int*)malloc(n * sizeof(int));
    if (!dst) {
        fprintf(stderr, "Error: malloc falló en copy_array()\n");
        exit(EXIT_FAILURE);
    }
    memcpy(dst, src, n * sizeof(int));
    return dst;
}

// Imprime un arreglo (debug)
void print_array(const int *arr, int n) {
    for (int i = 0; i < n; i++)
        printf("%d ", arr[i]);
    putchar('\n');
}

// Traduce distribución a texto para CSV
const char* dist_to_string(int dist) {
    switch (dist) {
        case DIST_UNIFORME:      return "Uniforme";
        case DIST_ORDENADO:      return "Ordenado";
        case DIST_INVERSO:       return "Inverso";
        case DIST_CASI_ORDENADO: return "Casi_Ordenado";
        case DIST_DUPLICADOS:    return "Duplicados";
        default:                 return "??";
    }
}
