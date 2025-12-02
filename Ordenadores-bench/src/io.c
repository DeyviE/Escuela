#include <stdio.h>
#include "io.h"
#include "generators.h"

static int ask_size() {
    int opcion;
    printf("\n=== SELECCIONE EL TAMANO DEL ARREGLO ===\n");
    printf("1) 100\n");
    printf("2) 200\n");
    printf("3) 300\n");
    printf("4) 400\n");
    printf("5) 500\n");
    printf("6) 1000\n");
    printf("7) 2500\n");
    printf("8) 5000\n");
    printf("9) 7500\n");
    printf("Opcion: ");
    scanf("%d", &opcion);

    switch(opcion) {
        case 1: return 100;
        case 2: return 200;
        case 3: return 300;
        case 4: return 400;
        case 5: return 500;
        case 6: return 1000;
        case 7: return 2500;
        case 8: return 5000;
        case 9: return 7500;
        default:
            printf("Opcion invalida, se usara 100 por defecto.\n");
            return 100;
    }
}

static DistributionType ask_distribution() {
    int opcion;
    printf("\n=== SELECCIONE LA DISTRIBUCION ===\n");
    printf("1) Uniforme\n");
    printf("2) Ordenado\n");
    printf("3) Inverso\n");
    printf("4) Casi Ordenado\n");
    printf("5) Duplicados\n");
    printf("Opcion: ");
    scanf("%d", &opcion);

    switch(opcion) {
        case 1: return DIST_UNIFORME;
        case 2: return DIST_ORDENADO;
        case 3: return DIST_INVERSO;
        case 4: return DIST_CASI_ORDENADO;
        case 5: return DIST_DUPLICADOS;
        default:
            printf("Opcion invalida, se usara Uniforme.\n");
            return DIST_UNIFORME;
    }
}

RunConfig get_run_config() {
    RunConfig cfg;
    cfg.size = ask_size();
    cfg.dist = ask_distribution();
    return cfg;
}
