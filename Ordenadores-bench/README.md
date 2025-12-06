# 🧪 ordenadores-bench
Banco de pruebas en C para comparar el rendimiento y estabilidad de cuatro algoritmos de ordenamiento, cada uno representando una clase distinta de complejidad algorítmica.

---

## 🎯 **Objetivos**

-   Implementar un entorno experimental estandarizado para la evaluación
    de algoritmos de ordenamiento.
-   Obtener métricas de:
    -   tiempo de ejecución,
    -   número de comparaciones,
    -   número de intercambios (swaps),
    -   estabilidad del método.
-   Analizar el desempeño de algoritmos pertenecientes a diferentes
    clases de complejidad algorítmica.
-   Registrar los resultados para facilitar su interpretación mediante
    herramientas de análisis y graficación.


| Complejidad | Algoritmo elegido |
|------------|------------------|
| O(n²)      | Insertion Sort    |
| O(n log n) | QuickSort         |
| O(n)       | Radix Sort        |
| Híbrido    | Introsort         |

## 🧪 **Parámetros experimentales**

Los experimentos se realizaron bajo las siguientes configuraciones:

-   **Tamaños de entrada:**\
    100, 200, 300, 400, 500, 1000, 2500, 5000, 7500

-   **Distribuciones evaluadas:**

    -   Uniforme aleatoria\
    -   Ordenada\
    -   Inversamente ordenada\
    -   Casi ordenada\
    -   Con duplicados

-   **Repeticiones:**\
    Un mínimo de **tres iteraciones** por combinación (*algoritmo ×
    tamaño × distribución*).

## 🏗️ Estructura del proyecto

ordenadores-bench/                # raíz del proyecto
├─ src/                           # código fuente en C
│  ├─ main.c                      # orquestador del programa
│  ├─ Makefile                    # reglas de compilación
│  │
│  ├─ generators.c / .h           # genera arreglos con diferentes distribuciones
│  ├─ io.c / .h                   # entrada del usuario y menú interactivo
│  ├─ metrics.c / .h              # temporizador, contadores de swaps y comparaciones
│  ├─ utils.c / .h                # utilidades comunes (validaciones, prints, etc.)
│  ├─ vector.h                    # typedefs y funciones para manejar arreglos
│  │
│  ├─ sorts/                      # algoritmos de ordenamiento
│  │   ├─ sort_interface.h        # firma común para todos los algoritmos
│  │   ├─ on2.c / .h              # Insertion Sort (O(n²))
│  │   ├─ onlogn.c / .h           # QuickSort (O(n log n))
│  │   ├─ linear.c / .h           # Radix Sort (O(n))
│  │   ├─ hybrid.c / .h           # Introsort (híbrido)
│  │   └─ helpers.c / .h          # instrumentación para contar swaps/comp
│  │
│  └─ obj/                        # objetos generados (*.o) por el Makefile
│
├─ results/                       # resultados de las corridas
│  └─ results.csv                 # archivo CSV acumulativo con métricas
│
├─ plot/                          # scripts para graficar resultados
│  ├─ plot.py                     # genera gráfica tiempo vs n por algoritmo
│  └─ requirements.txt            # dependencias de Python
│
├─ README.md                      # documentación del proyecto
└─ docs/                          # información técnica opcional
   └─ design.md                   # diseño conceptual del sistema

## 🏃 Compilación y ejecución

Requisitos:

- GCC (compatible con `-std=c11`)
- Python 3 (solo si deseas graficar)
- Instalar requisitos (Matplotlib) pip install -r requirements.txt o sudo apt install python3-matplotlib



### Compilar

Desde la carpeta `src/`:

```bash
make

Nota: Para Radix Sort las comparaciones no aplican (NA).

### Ejecutar

Desde la carpeta `src/`:

```bash
./bench

Desde la carpeta `plot/`:

```bash
python3 plot.py