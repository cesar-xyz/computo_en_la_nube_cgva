/*
 * Programa: Suma Paralela de Arreglos con OpenMP
 * Autor: César Guillermo Vázquez Alvarez
 * Fecha: Febrero 2026
 *
 * Descripción: Este programa demuestra el uso de programación paralela
 * utilizando OpenMP para sumar dos arreglos de forma eficiente,
 * distribuyendo el trabajo entre múltiples hilos.
 */

#include <iostream>
#include <omp.h>
#include <cstdlib>
#include <ctime>

using namespace std;

// Constante para definir el tamaño de los arreglos
const int TAMANO_ARREGLO = 1000;

int main() {
    // Declaración de los arreglos
    int A[TAMANO_ARREGLO];
    int B[TAMANO_ARREGLO];
    int R[TAMANO_ARREGLO]; // Arreglo resultado

    // Inicializar semilla para números aleatorios
    srand(static_cast<unsigned int>(time(0)));

    // Generar valores aleatorios para los arreglos A y B
    cout << "=== SUMA PARALELA DE ARREGLOS CON OPENMP ===" << endl;
    cout << "Generando " << TAMANO_ARREGLO << " elementos aleatorios para cada arreglo..." << endl;

    for (int i = 0; i < TAMANO_ARREGLO; i++) {
        A[i] = rand() % 100 + 1;  // Valores entre 1 y 100
        B[i] = rand() % 100 + 1;
    }

    // Mostrar información sobre los hilos disponibles
    int num_hilos = omp_get_max_threads();
    cout << "\nNumero de hilos disponibles: " << num_hilos << endl;

    // Medir tiempo de inicio
    double tiempo_inicio = omp_get_wtime();

    // ============================================
    // SUMA PARALELA UTILIZANDO OpenMP
    // ============================================
    #pragma omp parallel for
    for (int i = 0; i < TAMANO_ARREGLO; i++) {
        R[i] = A[i] + B[i];

        // Mostrar qué hilo procesa ciertos elementos (solo algunos para no saturar la salida)
        if (i % 250 == 0) {
            #pragma omp critical
            {
                cout << "Hilo " << omp_get_thread_num() << " procesando indice " << i << endl;
            }
        }
    }

    // Medir tiempo de fin
    double tiempo_fin = omp_get_wtime();
    double tiempo_total = tiempo_fin - tiempo_inicio;

    // ============================================
    // IMPRESIÓN DE RESULTADOS
    // ============================================
    cout << "\n=== PRIMEROS 5 ELEMENTOS ===" << endl;
    cout << "Indice\tA[i]\tB[i]\tR[i]=A[i]+B[i]" << endl;
    cout << "------\t----\t----\t--------------" << endl;

    for (int i = 0; i < 5; i++) {
        cout << i << "\t" << A[i] << "\t" << B[i] << "\t" << R[i] << endl;
    }

    cout << "\n=== ULTIMOS 5 ELEMENTOS ===" << endl;
    cout << "Indice\tA[i]\tB[i]\tR[i]=A[i]+B[i]" << endl;
    cout << "------\t----\t----\t--------------" << endl;

    for (int i = TAMANO_ARREGLO - 5; i < TAMANO_ARREGLO; i++) {
        cout << i << "\t" << A[i] << "\t" << B[i] << "\t" << R[i] << endl;
    }

    cout << "\n=== ESTADISTICAS ===" << endl;
    cout << "Tamano de los arreglos: " << TAMANO_ARREGLO << " elementos" << endl;
    cout << "Numero de hilos utilizados: " << num_hilos << endl;
    cout << "Tiempo de ejecucion paralela: " << tiempo_total << " segundos" << endl;

    return 0;
}

