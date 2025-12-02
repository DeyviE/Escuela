#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "generators.h"
#include "vector.h"

#define STABILITY_FACTOR 100000


void init_generator() {
    srand((unsigned)time(NULL));
}

// Generador base de números aleatorios
static int randomInt() {
    return rand() % 10000; // rango 0 - 9999
}

// DISTRIBUCIONES

static void fill_uniforme(int* arr, int n) {
    for(int i = 0; i < n; i++)
        arr[i] = randomInt();
}

static void fill_ordenado(int* arr, int n) {
    for(int i = 0; i < n; i++)
        arr[i] = i; // creciente
}

static void fill_inverso(int* arr, int n) {
    for(int i = 0; i < n; i++)
        arr[i] = n - i; // decreciente
}

static void fill_casi_ordenado(int* arr, int n) {
    fill_ordenado(arr, n);
    // Intercambia unos pocos elementos (~5%) para desordenarlo ligeramente
    int swaps = n * 0.05;
    for(int i = 0; i < swaps; i++) {
        int a = rand() % n;
        int b = rand() % n;
        int tmp = arr[a];
        arr[a] = arr[b];
        arr[b] = tmp;
    }
}

static void fill_duplicados(int* arr, int n) {
    // Solo 10 valores distintos
    for(int i = 0; i < n; i++)
        arr[i] = rand() % 10;
}

// FUNCIÓN PRINCIPAL DEL MÓDULO
int* generate_numbers(int n, DistributionType dist) {
    int* arr = (int*)malloc(n * sizeof(int));
    if (!arr) return NULL;

    switch(dist) {
        case DIST_UNIFORME:
            fill_uniforme(arr, n);
            break;
        case DIST_ORDENADO:
            fill_ordenado(arr, n);
            break;
        case DIST_INVERSO:
            fill_inverso(arr, n);
            break;
        case DIST_CASI_ORDENADO:
            fill_casi_ordenado(arr, n);
            break;
        case DIST_DUPLICADOS:
            fill_duplicados(arr, n);
            break;
        default:
            free(arr);
            return NULL;
    }

    for (int i = 0; i < n; i++) {
        int value = arr[i];
        arr[i] = value * STABILITY_FACTOR + i;
    }

    return arr;
}
