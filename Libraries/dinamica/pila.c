#include "pila.h"
#define MIN(x,y) ((x)>=(y)?(x):(y))

void crear_pila(t_pila* pp)//pp: puntero a pila
{
    *pp = NULL;
}

int poner_en_pila(t_pila* pp, const void* dato, size_t tam)//push
{
    tNodo* nue = malloc(sizeof(tNodo));

    if(!nue)
        return PILA_LLENA;
    nue->info = malloc(tam);
    if(!nue->info)
    {
        free(nue);
        return PILA_LLENA;
    }
    nue->tamInfo = tam;
    memcpy(nue->info,dato,tam);
    nue->sig = *pp;//el siguiente del nuevo tope apunta al que antes era el tope
    *pp = nue;//nuevo tope de pila

    return OK;
}

int sacar_de_pila(t_pila* pp, void* dato, size_t tam)//pop
{
    tNodo* elim = *pp;

    if(!elim)
        return PILA_VACIA;
    memcpy(dato,elim->info,MIN(elim->tamInfo,tam));
    *pp = elim->sig;
    free(elim->info);
    free(elim);

    return OK;
}

int ver_tope_pila(t_pila* pp, void* dato, size_t tam)
{
    tNodo* tope = *pp;

    if(!tope)
        return PILA_VACIA;
    memcpy(dato,tope->info,MIN(tope->tamInfo,tam));

    return OK;
}

int pila_vacia(const t_pila* pp)
{
    if(!*pp)
        return 1;

    return 0;
}

int pila_llena(const t_pila* pp, size_t tam)
{
    (void)pp;
    void* info;
    void* nodo = malloc(sizeof(tNodo));
    if(!nodo)
        return 1;
    info = malloc(tam);
    free(info);
    free(nodo);

    return !info;
}

void vaciar_pila(t_pila* pp)
{
    tNodo* elim;
    while(*pp)
    {
        elim = *pp;
        free(elim->info);
        *pp = elim->sig;
        free(elim);
    }
}
