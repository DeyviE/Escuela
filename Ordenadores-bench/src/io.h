#ifndef IO_H
#define IO_H

#include "generators.h"

// Estructura para devolver la configuración de una corrida
typedef struct {
    int size;              // tamaño del arreglo
    DistributionType dist; // tipo de distribución
} RunConfig;

// Muestra menú y obtiene configuración del usuario
RunConfig get_run_config();

#endif // IO_H
