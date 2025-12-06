#ifndef UTILS_H
#define UTILS_H

// Convierte un long a cadena (usado para escribir en CSV)
const char* long_to_str(long v);

// Copia un arreglo dinámicamente
int* copy_array(const int *src, int n);

// Imprime un arreglo (solo para depuración)
void print_array(const int *arr, int n);

// Convierte el tipo de distribución a string (para CSV)
const char* dist_to_string(int dist);

#endif

