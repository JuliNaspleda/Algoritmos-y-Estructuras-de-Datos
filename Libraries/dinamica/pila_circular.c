#include "pila_circular.h"
#define MIN(x,y) ((x)>=(y)?(x):(y))

void crear_pila(tPila* pp)
{
    *pp = NULL;
}

//para poner en pila en una lista circular, tengo que pensar primero si hay espacio en la pila y luego si es el primero para saber si apunta a si mismo
int poner_en_pila(tPila* pp, const void* dato, size_t tam)
{
    tNodo* nue = malloc(sizeof(tNodo));
    if(!nue)
        return 0; //pila llena
    nue->info = malloc(tam);
    if(!nue->info)
        return 0; //pila llena
    nue->tamInfo = tam;
    memcpy(nue->info,dato,tam);
    if(!*pp)
        *pp = nue;
    else
        nue->sig = (*pp)->sig;
    (*pp)->sig = nue;

    return 1;
}

//para sacar de pila primero tengo que preguntarme si la pila esta vacia
int sacar_de_pila(tPila* pp, void* dato, size_t tam)
{
    tNodo* elim;
    if(!*pp)
        return 0; //pila vacia
    elim = (*pp)->sig;
    memcpy(dato,elim->info,MIN(tam,elim->tamInfo));
    if(elim!=elim->sig)//si el que elimino no es el ultimo que queda en la pila
        (*pp)->sig = elim->sig;
    else
        *pp = NULL;
    free(elim->info);
    free(elim);

    return 1;
}

int ver_tope_pila(const tPila* pp, void* dato, size_t tam)
{
    tNodo* tope;

    if(!*pp)
        return 0; //pila vacia
    tope = (*pp)->sig;
    memcpy(dato,tope->info,MIN(tam,tope->tamInfo));
    return 1;
}

int pila_vacia(const tPila* pp)
{
    if(!*pp)
        return 1;
    return 0;
}

int pila_llena(const tPila* pp, size_t tam)
{
    void* nodo,* info;
    nodo = malloc(sizeof(tNodo));
    if(!nodo)
        return 1;
    info = malloc(tam);
    free(nodo);
    free(info);
    return !info;
}

void vaciar_pila(tPila* pp)
{
    tNodo* elim;

    if(!*pp)
        return;
    elim = (*pp)->sig;
    while(elim!=elim->sig)
    {
        (*pp)->sig = elim->sig;
        free(elim->info);
        free(elim);
        elim = (*pp)->sig;
    }
    free(elim->info);
    free(elim);
    *pp = NULL;
}
