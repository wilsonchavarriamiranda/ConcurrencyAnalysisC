#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

long long int contador_global = 0; // Variable global para contar el número de iteraciones
int const iteraciones = 10000000; // Número de iteraciones que cada hilo realizará
int const num_hilos = 4; // Número de hilos a crear
long long int esperado = iteraciones * num_hilos; // Valor esperado del contador global después de todas las iteraciones
volatile int candado_casero = 0; //candado para la ejecución de la sección crítica

void* operacion_insegura(void* arg){
    int id_hilo = *(int*)arg; // Obtener el ID del hilo
    for(int i = 0; i < iteraciones; i++){
        while(candado_casero==1); // Esperar a que el candado esté libre
        candado_casero = 1; // Cerrar el candado
        contador_global++; // Incrementar el contador global sin protección
        candado_casero = 0; // Abrir el candado
    }
    printf("Hilo %d ha terminado.\n", id_hilo);
    return NULL;
}

int main(){

    pthread_t hilos [num_hilos]; // Array para almacenar los identificadores de los hilos
    int ids[num_hilos]; // Array para almacenar los IDs de los hilos
    
    for(int i = 0; i < num_hilos; i++){
        ids[i] = i; // Asignar un ID a cada hilo
        if(pthread_create(&hilos[i], NULL, operacion_insegura, &ids[i]) != 0){
            fprintf(stderr, "Error al crear el hilo %d.\n", i);
            return 1;
        }
    }

    for(int i = 0; i < num_hilos; i++){
        pthread_join(hilos[i], NULL); // Esperar a que cada hilo termine
    }

    printf("Valor final del contador global: %lld\n", contador_global);
    printf("Valor esperado del contador global: %lld\n", esperado);
}