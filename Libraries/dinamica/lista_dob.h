#ifndef PILA_H_INCLUDED
#define PILA_H_INCLUDED

#include <stdlib.h>
#include <string.h>

typedef struct sNodo
{
    void* info;
    size_t tamInfo;
    struct sNodo* sig,
                * ant;
}tNodo;

typedef tNodo* tLista;

void crear_lista(tLista* pl);
int poner_primero_lista(tLista* pl, const void* dato, size_t tam);
int sacar_primero_lista(tLista* pl, void* dato, size_t tam);
int sacar_ultimo_lista(tLista* pl, void* dato, size_t tam);
int poner_ultimo_lista(tLista* pl, const void* dato, size_t tam);
int poner_pos_lista(tLista* pl, const void* dato, size_t tam, unsigned pos);
int poner_orden_lista(tLista* pl, const void* dato, size_t tam, int cmp(const void*,const void*));
int sacar_elem_lista(tLista* pl, void* dato, size_t tam, int cmp(const void*, const void*));
int sacar_elem_ord_lista(tLista* pl, void* dato, size_t tam, int cmp(const void*,const void*));
int lista_vacia(const tLista* pl);
int lista_llena(const tLista* pl, size_t tam);
void vaciar_lista(tLista* pl);
void map(tLista* pl, void accion(void*, void*), void* param);
int ver_primero_lista(tLista* pl, void* dato, size_t tam);
int ver_ultimo_lista(tLista* pl, void* dato, size_t tam);
int ver_siguiente_lista(tLista* pl, void* dato, size_t tam);
int ver_anterior_lista(tLista* pl, void* dato, size_t tam);

#endif // PILA_H_INCLUDED
