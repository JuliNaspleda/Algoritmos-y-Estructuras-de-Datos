#ifndef LIB_H_INCLUDED
#define LIB_H_INCLUDED

#include <stdlib.h>

#define TAM_PILA 60000
#define TAM_COLA 60000

#define USAR_NODO_SIMPLE

//#define USAR_PILA_ESTATICA
#define USAR_PILA_DINAMICA
//#define USAR_COLA_ESTATICA
#define USAR_COLA_DINAMICA
#define USAR_LISTA_SIMPLE
#define USAR_ARBOL

#ifdef USAR_NODO_SIMPLE
typedef struct sNodo
{
    void* info;
    size_t tamInfo;
    struct sNodo* sig;
}tNodo;
#endif // USAR_NODO_SIMPLE

#ifdef USAR_PILA_ESTATICA
typedef struct
{
    char vec[TAM_PILA]; //vector de bytes
    unsigned tope;
}tPila;
#endif // USAR_PILA_ESTATICA

#ifdef USAR_PILA_DINAMICA
typedef tNodo* tPila;
#endif // USAR_PILA_DINAMICA

#ifdef USAR_COLA_ESTATICA
typedef struct
{
    char vec[TAM_COLA];
    unsigned pri,
             ult; //primero disponible despues del ultimo
    size_t tamDisp;
}tCola;
#endif // USAR_COLA_ESTATICA

#ifdef USAR_COLA_DINAMICA
typedef struct
{
    tNodo* pri,
         * ult;
}tCola;
#endif // USAR_COLA_DINAMICA

#ifdef USAR_LISTA_SIMPLE
typedef tNodo* tLista;
#endif // USAR_LISTA_SIMPLE

#ifdef USAR_ARBOL
typedef struct sNodoArbol
{
    void* info;
    size_t tamInfo;
    struct sNodoArbol* izq,
                     * der;
}tNodoArbol;

typedef tNodoArbol* tArbol;
#endif // USAR_ARBOL

void crear_pila(tPila* pp);
int poner_en_pila(tPila* pp, const void* dato, size_t tam);
int sacar_de_pila(tPila* pp, void* dato, size_t tam);
int ver_tope_pila(const tPila* pp, void* dato, size_t tam);
int pila_llena(const tPila* pp, size_t tam);
int pila_vacia(const tPila* pp);
void vaciar_pila(tPila* pp);

void crear_cola(tCola* pc);
int poner_en_cola(tCola* pc, const void* dato, size_t tam);
int sacar_de_cola(tCola* pc, void* dato, size_t tam);
int ver_frente_cola(const tCola* pc, void* dato, size_t tam);
int cola_llena(const tCola* pc, size_t tam);
int cola_vacia(const tCola* pc);
void vaciar_cola(tCola* pc);

void crear_lista(tLista* pl);
int insertar_primero_lista(tLista* pl, const void* dato, size_t tam);
int insertar_ordenado_lista(tLista* pl, const void* dato, size_t tam, int cmp(const void*,const void*));
int sacar_de_lista(tLista* pl, void* dato, size_t tam, int cmp(const void*,const void*));
int lista_llena(const tLista* pl, size_t tam);
int lista_vacia(const tLista* pl);
void vaciar_lista(tLista* pl);
void ordenar_seleccion_lista(tLista* pl, int cmp(const void*,const void*));
void map(tLista* pl, void accion(void*, void*), void* param);

void crear_arbol(tArbol* pa);
int poner_en_arbol(tArbol* pa, const void* dato, size_t tam, int cmp(const void*,const void*));
int sacar_de_arbol(tArbol* pa, void* dato, size_t tam, int cmp(const void*,const void*));
int altura_arbol(const tArbol* pa);
void recorrer_en_orden(tArbol* pa, void* params, void accion(void*,void*,size_t,unsigned));
int arbol_vacio(const tArbol* pa);
void vaciar_arbol(tArbol* pa);

#endif // LIB_H_INCLUDED
