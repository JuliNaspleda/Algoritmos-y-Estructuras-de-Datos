#ifndef ARBOL_H_INCLUDED
#define ARBOL_H_INCLUDED
#include <stdlib.h>

typedef struct sNodoArbol
{
    void* info;
    size_t tamInfo;
    struct sNodoArbol* izq,
                     * der;
}tNodoArbol;

typedef tNodoArbol* tArbol;//ARBOL BINARIO DE BUSQUEDA

void crear_arbol(tArbol* pa);
int poner_en_arbol(tArbol* pa, const void* dato, size_t tam, int cmp(const void*, const void*));
int poner_en_arbol_iterativo(tArbol* pa, const void* dato, size_t tam, int cmp(const void*, const void*));
int sacar_de_arbol(tArbol* pa, void* dato, size_t tam, int cmp(const void*, const void*));
int buscar_en_arbol(tArbol* pa, void* dato, size_t tam, int cmp(const void*, const void*));
void recorrer_preorden_simple(tArbol* pa, void accion(void*, void*), void* param);
void recorrer_inorden_simple(tArbol* pa, void accion(void*, void*), void* param);
void recorrer_posorden_simple(tArbol* pa, void accion(void*, void*), void* param);
void recorrer_preorden(tArbol* pa, void accion(void*,size_t,unsigned,void*),void* param);
void recorrer_inorden(tArbol* pa, void accion(void*,size_t,unsigned,void*),void* param);
void recorrer_posorden(tArbol* pa, void accion(void*,size_t,unsigned,void*),void* param);
unsigned altura_arbol(const tArbol* pa);
unsigned cant_nodos_arbol(const tArbol* pa);
int es_completo(const tArbol* pa);
int es_balanceado(const tArbol* pa);
int es_balanceado_AVL(const tArbol* pa);
int cargar_desde_vec_ordenado(tArbol* pa, void* vec, unsigned ce, size_t tam);
int cargar_desde_archivo_ordenado(tArbol* pa, const char* filepath, size_t tam);
void vaciar_arbol(tArbol* pa);

#endif // ARBOL_H_INCLUDED
