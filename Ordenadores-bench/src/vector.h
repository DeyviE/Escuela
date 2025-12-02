#ifndef VECTOR_H
#define VECTOR_H

#include <stdlib.h>
#include <string.h>

// Vector dinámico simple para enteros
typedef struct {
    int* data;     // puntero al arreglo
    size_t size;   // número de elementos
} Vector;

// Crea un vector vacío
static inline Vector vector_create(size_t size) {
    Vector v;
    v.size = size;
    v.data = (int*)malloc(size * sizeof(int));
    return v;
}

// Libera memoria del vector
static inline void vector_destroy(Vector* v) {
    if (v->data) free(v->data);
    v->data = NULL;
    v->size = 0;
}

// Copia un vector a otro
static inline Vector vector_clone(const Vector* src) {
    Vector v = vector_create(src->size);
    memcpy(v.data, src->data, src->size * sizeof(int));
    return v;
}

// Convierte un arreglo int* existente a Vector (sin copiar datos)
static inline Vector vector_wrap(int* arr, size_t size) {
    Vector v;
    v.data = arr;
    v.size = size;
    return v;
}

#endif // VECTOR_H