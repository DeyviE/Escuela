#include "helpers.h"

#define FACTOR 100000
#define VALUE(x) ((x) / FACTOR)
#define INDEX(x) ((x) % FACTOR)

long long instr_swaps = 0;
long long instr_comparisons = 0;

void instr_swap(int *a, int *b) {
    int tmp = *a;
    *a = *b;
    *b = tmp;
    instr_swaps++;
}

// ---- COMPARACIONES SOLO POR VALUE -----

bool instr_cmp_lt(int a, int b) {
    instr_comparisons++;
    return VALUE(a) < VALUE(b);
}

bool instr_cmp_le(int a, int b) {
    instr_comparisons++;
    return VALUE(a) <= VALUE(b);
}

bool instr_cmp_eq(int a, int b) {
    instr_comparisons++;
    return VALUE(a) == VALUE(b);
}

bool instr_cmp_gt(int a, int b) {
    instr_comparisons++;
    return VALUE(a) > VALUE(b);
}


// ---- CHEQUEO REAL DE ESTABILIDAD ----
// Si VALUE(x) es igual, debe conservarse el orden de indices originales
bool check_stability(int *original, int *sorted, int n) {

    // Construimos mapa VALUE -> orden original
    // Usamos INDEX(x) directamente ya que fue codificado así.
    for (int i = 1; i < n; i++) {

        int v1 = VALUE(sorted[i - 1]);
        int v2 = VALUE(sorted[i]);

        // elementos con diferente VALUE no importan
        if (v1 != v2) continue;

        // Si VALUE es igual, revisamos orden por índice original
        int idx1 = INDEX(sorted[i - 1]);
        int idx2 = INDEX(sorted[i]);

        // Si el índice original va al revés → NO estable
        if (idx1 > idx2)
            return false;
    }

    return true;
}

