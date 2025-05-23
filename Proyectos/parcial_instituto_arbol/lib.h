#ifndef LIB_H_INCLUDED
#define LIB_H_INCLUDED

#include <stdlib.h>
#include <stdio.h>

typedef struct sNodoArbol
{
    void* info;
    size_t tamInfo;
    struct sNodoArbol* izq,
                     * der;
}tNodoArbol;

typedef tNodoArbol* tArbol;

void crear_arbol(tArbol* pa);
int insertar_desde_archivo_ordenado(tArbol* pa, void* filepath, size_t tam);
void recorrer_en_orden(tArbol* pa, void accion(void*,void*),void* params);
int sacar_de_arbol(tArbol* pa, void* dato, size_t tam, int cmp(const void*,const void*));
int modificar_estado_alumno(char* filepath, int pos);
void vaciar_arbol(tArbol* pa);

#endif // LIB_H_INCLUDED
