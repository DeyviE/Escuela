#ifndef SORT_INTERFACE_H
#define SORT_INTERFACE_H

#include "../metrics.h"
#include "../vector.h"

// Firma estándar para todos los algoritmos de ordenamiento
typedef void (*sort_fn)(int *arr, int n, metrics_t *metrics);

#endif
