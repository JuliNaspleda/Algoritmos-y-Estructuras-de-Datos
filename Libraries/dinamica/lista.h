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
void ordenar_sel_lista(tLista* pl, int cmp(const void*,const void*));
void map(tLista* pl, void accion(void*, void*), void* param);
void filter(tLista* pl, int cond(const void*,void*), void* param);
void* reduce(tLista* pl, void* reduc,void accion(const void*,void*,void*),void* param);
void eliminar_duplicados(tLista* pl, int cmp(const void*,const void*));
void eliminar_todos_duplicados(tLista* pl, int cmp(const void*,const void*));
void eliminar_no_duplicados(tLista* pl, int cmp(const void*,const void*));
int poner_orden_menores_lista(tLista* pl, const void* dato, size_t tam, int cmp(const void*,const void*));
int insertar_top_n(tLista* pl, const void* dato, size_t tam, int cmp(const void*,const void*),unsigned n);
int insertar_en_podio(tLista* pl, void* dato, size_t tam, int cmp(const void*,const void*));
void rmap(const tLista* pl, void accion(void*,void*),void* param);//de atras para adelante, recursiva

#endif // PILA_H_INCLUDED
