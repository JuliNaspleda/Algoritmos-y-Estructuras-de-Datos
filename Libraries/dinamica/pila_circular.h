#ifndef PILA_H_INCLUDED
#define PILA_H_INCLUDED

#include <stdlib.h>
#include <string.h>

typedef struct sNodo
{
    void* info;
    size_t tamInfo;
    struct sNodo* sig;
}tNodo;

typedef tNodo* tPila;

void crear_pila(tPila* pp);
int poner_en_pila(tPila* pp, const void* dato, size_t tam);
int sacar_de_pila(tPila* pp, void* dato, size_t tam);
int ver_tope_pila(const tPila* pp, void* dato, size_t tam);
int pila_vacia(const tPila* pp);
int pila_llena(const tPila*pp, size_t tam);
void vaciar_pila(tPila* pp);

#endif // PILA_H_INCLUDED
