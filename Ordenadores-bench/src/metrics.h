#ifndef METRICS_H
#define METRICS_H

#include <time.h>

// Estructura de métricas recolectadas por cada algoritmo
typedef struct {
    unsigned long comparisons; // comparaciones entre elementos (si aplica)
    unsigned long swaps;       // intercambios / movimientos
    double time_ms;            // tiempo total en milisegundos
    clock_t start;             // marca de tiempo interna (inicio)
    clock_t end;               // marca de tiempo interna (fin)
    int stable;                // -1 = no evaluado, 1 = SI, 0 = NO
} Metrics;

typedef Metrics metrics_t;

// Crea e inicializa métricas en cero
static inline Metrics metrics_create(void) {
    Metrics m;
    m.comparisons = 0;
    m.swaps = 0;
    m.time_ms = 0.0;
    m.start = 0;
    m.end = 0;
    m.stable = -1;
    return m;
}

// Resetea métricas (útil antes de cada corrida)
static inline void metrics_reset(Metrics *m) {
    if (!m) return;
    m->comparisons = 0;
    m->swaps = 0;
    m->time_ms = 0.0;
    m->start = 0;
    m->end = 0;
    m->stable = -1;
}

// Marca inicio del conteo de tiempo
static inline void metrics_start(Metrics *m) {
    if (!m) return;
    m->start = clock();
}

// Marca fin y calcula tiempo total en milisegundos
static inline void metrics_stop(Metrics *m) {
    if (!m) return;
    m->end = clock();
    m->time_ms = ((double)(m->end - m->start) * 1000.0) / CLOCKS_PER_SEC;
}

#endif // METRICS_H