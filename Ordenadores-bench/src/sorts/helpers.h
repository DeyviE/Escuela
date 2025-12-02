#ifndef HELPERS_H
#define HELPERS_H

#include <stdbool.h>

extern long long instr_swaps;
extern long long instr_comparisons;

void instr_swap(int *a, int *b);

// Comparaciones basadas SOLO en el valor real (value = x / FACTOR)
bool instr_cmp_lt(int a, int b);
bool instr_cmp_le(int a, int b);
bool instr_cmp_eq(int a, int b);
bool instr_cmp_gt(int a, int b);

// Verifica estabilidad usando VALUE(x) e índices codificados
bool check_stability(int *original, int *sorted, int n);

#endif
