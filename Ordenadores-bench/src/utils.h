#ifndef UTILS_H
#define UTILS_H

/* Convierte un long a string estática segura */
const char* long_to_str(long v);

/* Copia un arreglo */
int* copy_array(const int *src, int n);

/* Imprime arreglo (opcional debug) */
void print_array(const int *arr, int n);

/* Convierte enum distribucion → texto */
const char* dist_to_string(int dist);

/* Verificación REAL de estabilidad post-ordenamiento */
int is_stable_after_sort(const int *original, const int *sorted, int n);

#endif
