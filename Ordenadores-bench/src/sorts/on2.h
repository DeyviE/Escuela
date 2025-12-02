#ifndef ON2_H
#define ON2_H

#include "../metrics.h"

/*
 * Implementación del Insertion Sort O(n^2)
 * Firma estándar para integrarse con sort_interface.h
 *
 * arr : arreglo de enteros
 * n   : tamaño
 * m   : estructura para métricas (comparaciones / swaps)
 */
void insertion_sort(int *arr, int n, Metrics *m);

#endif // ON2_H
