#include "utils.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "generators.h"  // para DistributionType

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
    for (int i = 0; i < n; i++) printf("%d ", arr[i]);
    putchar('\n');
}

// Traduce distribución a texto para CSV
const char* dist_to_string(int dist) {
    switch(dist) {
        case DIST_UNIFORME:      return "Uniforme";
        case DIST_ORDENADO:      return "Ordenado";
        case DIST_INVERSO:       return "Inverso";
        case DIST_CASI_ORDENADO: return "Casi_Ordenado";
        case DIST_DUPLICADOS:    return "Duplicados";
        default:                 return "??";
    }
}

/* ---------------------------------------------------------------------
   VERIFICACIÓN REAL DE ESTABILIDAD

   Un algoritmo es estable si, para valores iguales, respeta el orden
   original relativo. Ejemplo:
   original: [5(a), 3(b), 5(c)]
   sorted:   [3(b), 5(a), 5(c)]     -> ESTABLE
   sorted:   [3(b), 5(c), 5(a)]     -> NO ESTABLE
------------------------------------------------------------------------ */
int is_stable_after_sort(const int *original, const int *sorted, int n) {
    /*
        Estrategia:
        - Para cada valor presente en sorted[]
        - Buscar sus ocurrencias en original respetando el orden
        - Si encontramos una inversión, NO es estable
    */

    int *pos = malloc(n * sizeof(int)); // marca posiciones ya usadas en original
    if (!pos) exit(EXIT_FAILURE);
    memset(pos, 0, n * sizeof(int));

    for (int i = 0; i < n; i++) {
        int val = sorted[i];
        int found = 0;

        for (int j = 0; j < n; j++) {
            if (!pos[j] && original[j] == val) {
                pos[j] = 1;
                found = 1;
                break;
            }
        }

        // Si no encontramos una coincidencia sin usar, se violó el orden
        if (!found) {
            free(pos);
            return 0; // NO estable
        }
    }

    free(pos);
    return 1; // ESTABLE
}

