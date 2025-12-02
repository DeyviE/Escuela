#ifndef GENERATORS_H
#define GENERATORS_H

#include "vector.h"

// Tipos de distribución que se pueden generar
typedef enum {
    DIST_UNIFORME,
    DIST_ORDENADO,
    DIST_INVERSO,
    DIST_CASI_ORDENADO,
    DIST_DUPLICADOS
} DistributionType;

// Inicializa la semilla aleatoria una sola vez
void init_generator();

// Genera un arreglo de enteros con tamaño n y distribución dist
int* generate_numbers(int n, DistributionType dist);

#endif // GENERATORS_H
