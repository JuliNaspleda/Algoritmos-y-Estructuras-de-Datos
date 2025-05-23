#include "lista_dob.h"
#define MIN(x,y) ((x)>=(y)?(x):(y))

//tLista* buscar_nodo_menor(tLista* pl, int cmp(const void*,const void*));
//void reubicar_menor(tLista* pl, tLista* menor);

void crear_lista(tLista* pl)
{
    *pl = NULL;
}

//antes de poner en la lista tengo que ver si hay espacio
int poner_primero_lista(tLista* pl, const void* dato, size_t tam)
{
    tNodo* nue = malloc(sizeof(tNodo)),
         * auxSig,
         * auxAnt;

    if(!nue)
        return 0; //lista llena
    nue->info = malloc(tam);
    if(!nue->info)
    {
        free(nue);
        return 0; //lista llena
    }
    memcpy(nue->info,dato,tam);
    nue->tamInfo = tam;
    auxSig = *pl;
    auxAnt = auxSig ? auxSig->ant : NULL;
    while(auxAnt)//me muevo al primero
    {
        auxSig = auxAnt;
        auxAnt = auxAnt->ant;
    }
    nue->ant = auxAnt;//el anterior del primero es null
    nue->sig = auxSig;
    if(auxSig)
        auxSig->ant = nue;
    *pl = nue;

    return 1;
}

int poner_ultimo_lista(tLista* pl, const void* dato, size_t tam)
{
    tNodo* nue = malloc(sizeof(tNodo)),
         * auxSig,
         * auxAnt;

    if(!nue)
        return 0; //lista llena
    nue->info = malloc(tam);
     if(!nue->info)
    {
        free(nue);
        return 0; //lista llena
    }
    memcpy(nue->info,dato,tam);
    nue->tamInfo = tam;
    auxSig = *pl;
    auxAnt = auxSig ? auxSig->ant : NULL;
    while(auxSig)//me muevo al ultimo
    {
        auxAnt = auxSig;
        auxSig = auxSig->sig;
    }
    nue->ant = auxAnt;
    nue->sig = auxSig;
    if(auxAnt)
        auxAnt->sig = nue;
    *pl = nue;

    return 1;
}

int poner_orden_lista(tLista* pl, const void* dato, size_t tam, int cmp(const void*,const void*))
{
    tNodo* nue,
         * auxAnt,
         * auxSig;

    nue = malloc(sizeof(tNodo));
    if(!nue)
        return 0; //lista llena
    nue->info = malloc(tam);
     if(!nue->info)
    {
        free(nue);
        return 0; //lista llena
    }
    auxSig = *pl;
    auxAnt = auxSig ? auxSig->ant : NULL;
    while(auxSig && cmp(dato,auxSig->info)>0)
    {
        auxAnt = auxSig;
        auxSig = auxSig->sig;
    }
    while(auxAnt && cmp(dato,auxAnt->info)<0)
    {
        auxSig = auxAnt;
        auxAnt = auxAnt->ant;
    }
    memcpy(nue->info,dato,tam);
    nue->tamInfo = tam;
    nue->sig = auxSig;
    nue->ant = auxAnt;
    if(auxAnt)
        auxAnt->sig = nue;
    if(auxSig)
        auxSig->ant = nue;
    *pl = nue;
    return 1;
}

int poner_pos_lista(tLista* pl, const void* dato, size_t tam, unsigned pos)
{
    tNodo* nue,
         * auxSig,
         * auxAnt;

    auxSig = *pl;
    auxAnt = auxSig ? auxSig->ant : NULL;
    while(auxAnt)//primero me muevo hacia la izquierda para luego empezar a decrementar pos
    {
        auxSig = auxAnt;
        auxAnt = auxAnt->ant;
    }
    while(auxSig && pos)
    {
        auxAnt = auxSig;
        auxSig = auxSig->sig;
        pos--;
    }
    if(pos)
        return 0; //posicion invalida
    //ahora que la pos es valida verifico si la lista esta llena o no
    nue = malloc(sizeof(tNodo));
    if(!nue)
        return 0; //lista llena
    nue->info = malloc(tam);
    if(!nue->info)
    {
        free(nue);
        return 0; //lista llena
    }
    memcpy(nue->info,dato,tam);
    nue->tamInfo = tam;
    nue->ant = auxAnt;
    nue->sig = auxSig;
    if(auxAnt)
        auxAnt->sig = nue;
    if(auxSig)
        auxSig->ant = nue;
    *pl = nue;
    return 1;
}

int sacar_primero_lista(tLista* pl, void* dato, size_t tam)
{
    tNodo* elim = *pl;
    if(!elim)
        return 0; //lista vacia
    while(elim->ant)//dejo elim apuntando al primer nodo
        elim = elim->ant;
    memcpy(dato,elim->info,MIN(tam,elim->tamInfo));
    if(elim->sig)
        elim->sig->ant = elim->ant; //elim->ant ES NULL
    *pl = elim->sig;
    free(elim->info);
    free(elim);
    return 1;
}

int sacar_ultimo_lista(tLista* pl, void* dato, size_t tam)
{
    tNodo* elim = *pl;
    if(!elim)
        return 0; //lista vacia
    while(elim->sig)
        elim = elim->sig;
    memcpy(dato,elim->info,MIN(tam,elim->tamInfo));
    if(elim->ant)
        elim->ant->sig = elim->sig; //elim->sig es null
    *pl = elim->ant;//dejo apuntando la lista al ultimo nodo que queda
    free(elim->info);
    free(elim);
    return 1;
}

int sacar_elem_lista(tLista* pl, void* dato, size_t tam, int cmp(const void*,const void*))
{
    tNodo* elim = *pl;//*pl apunta al "centro", primero veo si el elemento esta a la izquierda, y luego veo si esta a la derecha
    if(!elim)
        return 0; //lista vacia
    while(elim && cmp(dato,elim->info))//busco el elemento hacia la izquierda
        elim = elim->ant;
    if(!elim)//si no lo encontré, vuelvo el puntero al centro
    {
        elim = (*pl)->sig;
        while(elim && cmp(dato,elim->info))//busco el elemento hacia la derecha
            elim = elim->sig;
    }
    if(!elim)
        return 0; //elemento no existente
    memcpy(dato,elim->info,MIN(tam,elim->tamInfo));
    if(elim->ant)
        elim->ant->sig = elim->sig;
    if(elim->sig)
        elim->sig->ant = elim->ant;
    *pl = elim->sig ? elim->sig : elim->ant;
    free(elim->info);
    free(elim);
    return 1;
}

int sacar_elem_ord_lista(tLista* pl, void* dato, size_t tam, int cmp(const void*,const void*))
{
    tNodo* elim = *pl;
    int comp;
    if(!elim)
        return 0; //lista vacia
    while((comp = cmp(dato,elim->info))<0 && elim->ant)
        elim = elim->ant;
    while((comp = cmp(dato,elim->info))>0 && elim->sig)
        elim = elim->sig;
    if(comp)
        return 0; //elemento no existente
    memcpy(dato,elim->info,MIN(tam,elim->tamInfo));
    if(elim->ant)
        elim->ant->sig = elim->sig;
    if(elim->sig)
        elim->sig->ant = elim->ant;
    *pl = elim->sig ? elim->sig : elim->ant;
    free(elim->info);
    free(elim);
    return 1;
}

int lista_vacia(const tLista* pl)
{
    if(!*pl)
        return 1;
    return 0;
}

int lista_llena(const tLista* pl, size_t tam)
{
    void* info,* nodo;
    nodo = malloc(sizeof(tNodo));
    if(!nodo)
        return 1;
    info = malloc(tam);
    free(nodo);
    free(info);
    return !info;
}

void vaciar_lista(tLista* pl)
{
    tNodo* elim,
         * aux;
    if(!*pl)
        return; //la lista ya esta vacia
    elim = (*pl)->ant;
    while(elim)//primero elimino los de la izquierda
    {
        aux = elim->ant;
        free(elim->info);
        free(elim);
        elim = aux;
    }
    elim = *pl;
    while(elim)//ahora elimino los de la derecha
    {
        aux = elim->sig;
        free(elim->info);
        free(elim);
        elim = aux;
    }
    *pl = NULL;
}

void map(tLista* pl, void accion(void*,void*), void* param)
{
//recorrer la lista y hacer algo con cada elemento
    tNodo* aux = *pl;
    if(!aux)
        return;
    while(aux->ant)
        aux = aux->ant;
    *pl = aux;//importante que sea antes del while para no perder la referencia
    while(*pl)
    {
        accion((*pl)->info,param);
        pl = &(*pl)->sig;
    }
}

int ver_primero_lista(tLista* pl, void* dato, size_t tam)
{
    tNodo* primero;

    if(!*pl)
        return 0; //lista vacia
    primero = *pl;
    while(primero->ant)
        primero = primero->ant;
    memcpy(dato,primero->info,MIN(tam,primero->tamInfo));
    *pl = primero;
    return 1;
}

int ver_ultimo_lista(tLista* pl, void* dato, size_t tam)
{
    tNodo* ultimo;
    if(!*pl)
        return 0; //lista vacia
    ultimo = *pl;
    while(ultimo->sig)
        ultimo = ultimo->sig;
    memcpy(dato,ultimo->info,MIN(tam,ultimo->tamInfo));
    *pl = ultimo;
    return 1;
}

int ver_siguiente_lista(tLista* pl, void* dato, size_t tam)
{
    tNodo* sig;
    if(!*pl)
        return 0; //lista vacia
    if(!(*pl)->sig)
        return 0; //es el ultimo
    sig = (*pl)->sig;
    memcpy(dato,sig->info,MIN(tam,sig->tamInfo));
    *pl = sig;
    return 1;
}

int ver_anterior_lista(tLista* pl, void* dato, size_t tam)
{
    tNodo* ant;
    if(!*pl)
        return 0; //lista vacia
    if(!(*pl)->ant)
        return 0; //es el primero
    ant = (*pl)->ant;
    memcpy(dato,ant->info,MIN(tam,ant->tamInfo));
    *pl = ant;
    return 1;
}
