#include "cola.h"
#include <string.h>
#define MIN(x,y) ((x)<(y) ? (x) : (y))

void crear_cola(tCola* pc)//pc: puntero a cola
{
    pc->pri = NULL;
    pc->ult = NULL;
}

int poner_en_cola(tCola* pc, const void* dato, size_t tam)//entra al final
{
    tNodo* nue = malloc(sizeof(tNodo));
    if(!nue)
        return 0; //cola llena
    nue->info = malloc(tam);
    if(!nue->info)
    {
        free(nue);
        return 0; //cola llena
    }
    memcpy(nue->info,dato,tam);
    nue->tamInfo = tam;
    nue->sig = NULL; //el nuevo ahora es el ultimo de la cola
    if(!pc->pri)
        pc->pri = nue;
    else
        pc->ult->sig = nue;
    pc->ult = nue;

    return 1;
}

int sacar_de_cola(tCola* pc, void* dato, size_t tam)//saco el primero
{
    tNodo* elim = pc->pri;
    if(!elim)
        return 0; //cola vacia
    memcpy(dato,elim->info,MIN(tam,elim->tamInfo));
    pc->pri = elim->sig;
    if(!pc->pri)
        pc->ult = NULL;
    free(elim->info);
    free(elim);

    return 1;
}

int ver_frente_cola(const tCola* pc, void* dato, size_t tam)
{
    tNodo* frente = pc->pri;
    if(!frente)
        return 0; //cola vacia
    memcpy(dato,frente->info,MIN(tam,frente->tamInfo));

    return 1;
}

int cola_llena(const tCola* pc, size_t tam)
{
    void* info;
    void* nodo = malloc(sizeof(tNodo));

    if(!nodo)
        return 1; //cola llena
    info = malloc(tam);
    free(nodo);
    free(info);

    return !info;
}

int cola_vacia(const tCola* pc)
{
    return !pc->pri;
}

void vaciar_cola(tCola* pc)
{
    tNodo* elim;

    while(pc->pri)
    {
        elim = pc->pri;
        pc->pri = elim->sig;
        free(elim->info);
        free(elim);
    }
    pc->ult = NULL;
}
