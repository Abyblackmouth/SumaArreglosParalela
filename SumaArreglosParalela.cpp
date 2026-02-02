// Programa para sumar dos arreglos en paralelo usando OpenMP
// Autor: Héctor Abraham Covarrubias Martinez
// Matricula: A01796905
// Fecha: 1 de febrero de 2026

#include <stdio.h>      // Para usar printf
#include <stdlib.h>     // Para usar rand() y srand()
#include <time.h>       // Para usar time()
#include <omp.h>        // Para usar OpenMP (paralelismo)

int main() {
    // Declaración de variables
    int N = 1000;           // Tamaño de los arreglos
    int A[1000];            // Primer arreglo
    int B[1000];            // Segundo arreglo
    int C[1000];            // Arreglo resultado (C = A + B)
    int i;                  // Variable para los ciclos

    // Mensaje
    printf("========================================\n");
    printf("  SUMA DE ARREGLOS EN PARALELO\n");
    printf("========================================\n\n");

    // PASO 1: Llenar los arreglos A y B con numeros aleatorios
    printf("Paso 1: Generando numeros aleatorios...\n");
    srand(time(NULL));      // Inicializar el generador de numeros aleatorios

    for (i = 0; i < N; i++) {
        A[i] = rand() % 100;    // Numeros aleatorios entre 0 y 99
        B[i] = rand() % 100;
    }
    printf("Arreglos generados correctamente!\n\n");

    // PASO 2: Mostrar los primeros 10 elementos para verificar
    printf("Paso 2: Mostrando los primeros 10 elementos:\n");
    printf("Arreglo A: ");
    for (i = 0; i < 10; i++) {
        printf("%d ", A[i]);
    }
    printf("\n");

    printf("Arreglo B: ");
    for (i = 0; i < 10; i++) {
        printf("%d ", B[i]);
    }
    printf("\n\n");

    // PASO 3: Verificacion de cuantos threads (hilos) estan disponibles
    printf("Paso 3: Informacion de procesamiento paralelo\n");
    int num_threads = omp_get_max_threads();
    printf("Numero de threads disponibles: %d\n", num_threads);
    printf("El trabajo se dividira entre estos %d threads\n\n", num_threads);

    // PASO 4: SUMA EN PARALELO usando OpenMP
    printf("Paso 4: Realizando la suma EN PARALELO...\n");

    // Ejecucion de for en paralelo - el for se ejecuta en paralelo
#pragma omp parallel for
    for (i = 0; i < N; i++) {
        C[i] = A[i] + B[i];     // Cada thread suma diferentes elementos

        // Mostrar que thread esta trabajando (solo para los primeros 10)
        if (i < 10) {
            int thread_id = omp_get_thread_num();
            printf("  Thread %d: C[%d] = %d + %d = %d\n",
                thread_id, i, A[i], B[i], C[i]);
        }
    }

    printf("\nSuma completada!\n\n");

    // PASO 5: Verificación del resultado mostrando los primeros 10 elementos
    printf("Paso 5: Verificando resultados (primeros 10 elementos):\n");
    printf("Arreglo C (resultado): ");
    for (i = 0; i < 10; i++) {
        printf("%d ", C[i]);
    }
    printf("\n\n");

    // PASO 6: Mostrar tambien los ultimos 10 elementos
    printf("Ultimos 10 elementos:\n");
    printf("Arreglo A: ");
    for (i = N - 10; i < N; i++) {
        printf("%d ", A[i]);
    }
    printf("\n");

    printf("Arreglo B: ");
    for (i = N - 10; i < N; i++) {
        printf("%d ", B[i]);
    }
    printf("\n");

    printf("Arreglo C: ");
    for (i = N - 10; i < N; i++) {
        printf("%d ", C[i]);
    }
    printf("\n\n");

    // Mensaje final
    printf("========================================\n");
    printf("  PROGRAMA TERMINADO EXITOSAMENTE\n");
    printf("========================================\n");

    // Pausar para ver los resultados
    printf("\nPresiona Enter para salir...");
    getchar();

    return 0;
}