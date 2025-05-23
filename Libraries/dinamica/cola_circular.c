#include "cola_circular.h"
#include <string.h>
#define MIN(x,y) ((x)<(y) ? (x) : (y))

void crear_cola(tCola* pc)
{
    *pc = NULL;
}

//para poner en cola primero veo si hay espacio. luego veo si estoy poniendo el primero o no
int poner_en_cola(tCola* pc, const void* dato, size_t tam)
{
    tNodo* nue = malloc(sizeof(tNodo));
    if(!nue)
        return 0; //cola llena
    nue->info = malloc(tam);
    if(!nue->info)
        return 0; //cola llena
    memcpy(nue->info,dato,tam);
    nue->tamInfo = tam;
    if(!*pc)
        nue->sig = nue;
    else
    {
        nue->sig = (*pc)->sig;
        (*pc)->sig = nue;
    }
    *pc = nue;
    return 1;
}

//para sacar de cola, primero tengo que ver si la cola tiene elementos. luego veo si estoy sacando el ultimo o no
int sacar_de_cola(tCola* pc, void* dato, size_t tam)
{
    tNodo* elim;

    if(!*pc)
        return 0; //pila vacia
    elim = (*pc)->sig;
    memcpy(dato,elim->info,MIN(tam,elim->tamInfo));
    if(elim!=elim->sig)
        (*pc)->sig = elim->sig;
    else
        *pc = NULL;
    free(elim->info);
    free(elim);
    return 1;
}

int ver_frente_cola(const tCola* pc, void* dato, size_t tam)
{
    tNodo* frente;

    if(!*pc)
        return 0; //cola vacia
    frente = (*pc)->sig;
    memcpy(dato,frente->info,MIN(tam,frente->tamInfo));
    return 1;
}

int cola_vacia(const tCola* pc)
{
    if(!*pc)
        return 1;
    return 0;
}

int cola_llena(const tCola* pc, size_t tam)
{
    void* nodo,* info;
    nodo = malloc(sizeof(tNodo));
    if(!nodo)
        return 1;
    info = malloc(tam);
    free(nodo);    free(info);
    return !info;
}

void vaciar_cola(tCola* pc)
{
    tNodo* elim;

    if(!*pc)
        return;
    elim = (*pc)->sig;
    while(elim!=elim->sig)
    {
        (*pc)->sig = elim->sig;
        free(elim->info);
        free(elim);
        elim = (*pc)->sig;
    }
    free(elim->info);
    free(elim);
    *pc = NULL;
}
