import csv
import matplotlib.pyplot as plt
from collections import defaultdict

# Archivo CSV de entrada
CSV_FILE = "../results/results.csv"

def cargar_datos():
    datos = defaultdict(lambda: {"n": [], "time": []})
    with open(CSV_FILE, "r", newline='') as f:
        reader = csv.DictReader(f)
        for row in reader:
            alg = row["Algoritmo"]
            n = int(row["Tamaño"])
            t = float(row["Tiempo_ms"])  # ya está en ms
            datos[alg]["n"].append(n)
            datos[alg]["time"].append(t)
    return datos

def plot_tiempos_por_algoritmo(datos):
    plt.figure()
    for algoritmo, info in datos.items():
        plt.plot(info["n"], info["time"], marker='o', label=algoritmo)

    plt.xlabel("Tamaño del vector (n)")
    plt.ylabel("Tiempo (ms)")
    plt.title("Comparación de rendimiento entre algoritmos")
    plt.legend()
    plt.grid(True)
    plt.tight_layout()
    plt.show()

def main():
    datos = cargar_datos()
    plot_tiempos_por_algoritmo(datos)

if __name__ == "__main__":
    main()
