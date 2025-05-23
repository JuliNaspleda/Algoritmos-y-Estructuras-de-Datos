#ifndef COLA_H_INCLUDED
#define COLA_H_INCLUDED
#define TAM_COLA 1024
#include <stdlib.h>

typedef struct
{
    char vec[TAM_COLA];
    unsigned pri;
    unsigned ult;//posicion siguiente al ultimo elemento
    size_t tamDisp;
}tCola;


void crear_cola(tCola* pc);//pc: puntero a cola
int poner_en_cola(tCola* pc, const void* dato, size_t tam);//entra al final
int sacar_de_cola(tCola* pc, void* dato, size_t tam);//saco el primero
int ver_frente_cola(const tCola* pc, void* dato, size_t tam);
int cola_llena(const tCola* pc, size_t tam);
int cola_vacia(const tCola* pc);
void vaciar_cola(tCola* pc);

#endif // COLA_H_INCLUDED
