#ifndef COLA_H_INCLUDED
#define COLA_H_INCLUDED

#include <stdlib.h>

typedef struct sNodo
{
    void* info;
    size_t tamInfo;
    struct sNodo* sig;
}tNodo;

typedef struct
{
    tNodo* pri;
    tNodo* ult;
}tCola;

void crear_cola(tCola* pc);//pc: puntero a cola
int poner_en_cola(tCola* pc, const void* dato, size_t tam);//entra al final
int sacar_de_cola(tCola* pc, void* dato, size_t tam);//saco el primero
int ver_frente_cola(const tCola* pc, void* dato, size_t tam);
int cola_llena(const tCola* pc, size_t tam);
int cola_vacia(const tCola* pc);
void vaciar_cola(tCola* pc);

#endif // COLA_H_INCLUDED
