#include "lib.h"
#include <string.h>
#define MIN(x,y) ((x) < (y) ? (x) : (y))

//#define USAR_PILA_ESTATICA
#define USAR_PILA_DINAMICA
//#define USAR_COLA_ESTATICA
#define USAR_COLA_DINAMICA
#define USAR_LISTA_SIMPLE

#ifdef USAR_PILA_ESTATICA
///PRIMITIVAS PARA PILA ESTÁTICA

void crear_pila(tPila* pp)
{
    pp->tope = TAM_PILA;
}

int poner_en_pila(tPila* pp, const void* dato, size_t tam)
{
    if(tam + sizeof(size_t) > pp->tope)
        return 0; // PILA LLENA

    pp->tope -= tam;
    memcpy(pp->vec + pp->tope, dato, tam);
    pp->tope -= sizeof(size_t);
    memcpy(pp->vec + pp->tope, &tam, sizeof(size_t));

    return 1;
}

int sacar_de_pila(tPila* pp, void* dato, size_t tam)
{
    size_t tamDato;

    if(pp->tope == TAM_PILA)
        return 0; //PILA VACIA

    memcpy(&tamDato, pp->vec + pp->tope, sizeof(size_t));
    pp->tope += sizeof(size_t);
    memcpy(dato, pp->vec + pp->tope, MIN(tam,tamDato));
    pp->tope += tamDato;

    return 1;
}

int ver_tope_pila(const tPila* pp, void* dato, size_t tam)
{
    size_t tamDato;

    if(pp->tope == TAM_PILA)
        return 0; //PILA VACIA

    memcpy(&tamDato, pp->vec + pp->tope, sizeof(size_t));
    memcpy(dato, pp->vec + pp->tope + sizeof(size_t), MIN(tam,tamDato));

    return 1;
}

int pila_llena(const tPila* pp, size_t tam)
{
    if(tam + sizeof(size_t) > pp->tope)
        return 1; //PILA LLENA
    return 0;
}

int pila_vacia(const tPila* pp)
{
    if(pp->tope == TAM_PILA)
        return 1; //PILA VACIA
    return 0;
}

void vaciar_pila(tPila* pp)
{
    pp->tope = TAM_PILA;
}

#endif

#ifdef USAR_PILA_DINAMICA
///PRIMITIVAS PARA PILA DINÁMICA

void crear_pila(tPila* pp)
{
    *pp = NULL;
}

int poner_en_pila(tPila* pp, const void* dato, size_t tam)
{
    tNodo* nue = malloc(sizeof(tNodo));
    if(!nue)
        return 0; //PILA LLENA, SIN MEMORIA
    nue->info = malloc(tam);
    if(!nue->info)
    {
        free(nue);
        return 0; //PILA LLENA, SIN MEMORIA
    }
    nue->sig = *pp;
    nue->tamInfo = tam;
    memcpy(nue->info,dato,tam);
    *pp = nue;

    return 1;
}

int sacar_de_pila(tPila* pp, void* dato, size_t tam)
{
    tNodo* elim;
    if(!*pp)
        return 0; //PILA VACIA
    elim = *pp;
    memcpy(dato,elim->info,MIN(elim->tamInfo,tam));
    *pp = elim->sig;
    free(elim->info);
    free(elim);

    return 1;
}

int ver_tope_pila(const tPila* pp, void* dato, size_t tam)
{
    tNodo* tope;
    if(!*pp)
        return 0; //PILA VACIA
    tope = *pp;
    memcpy(dato,tope->info,MIN(tope->tamInfo,tam));

    return 1;
}

int pila_llena(const tPila* pp, size_t tam)
{
    (void)pp;
    void* nodo,
        * info;
    nodo = malloc(sizeof(tNodo));
    if(!nodo)
        return 1; //SIN MEMORIA, PILA LLENA
    info = malloc(tam);
    free(nodo);
    free(info);

    return !info;
}

int pila_vacia(const tPila* pp)
{
    if(!*pp)
        return 1;
    return 0;
}

void vaciar_pila(tPila* pp)
{
    tNodo* elim;

    while(*pp)
    {
        elim = *pp;
        *pp = elim->sig;
        free(elim->info);
        free(elim);
    }
}

#endif // USAR_PILA_DINAMICA

#ifdef USAR_COLA_ESTATICA

void crear_cola(tCola* pc)
{
    pc->pri = 0;
    pc->ult = 0;
    pc->tamDisp = TAM_COLA;
}

int poner_en_cola(tCola* pc, const void* dato, size_t tam)
{
    size_t ini,fin;

    if(pc->tamDisp < tam + sizeof(size_t))
        return 0; //COLA LLENA

    if((ini = MIN(sizeof(size_t),TAM_COLA-pc->ult)))
        memcpy(pc->vec + pc->ult,&tam,ini);
    if((fin = sizeof(size_t)-ini))
    {
        memcpy(pc->vec,(char*)&tam + ini,fin);
        pc->ult = fin;
    }
    else
        pc->ult += ini;

    if((ini = MIN(tam,TAM_COLA-pc->ult)))
        memcpy(pc->vec + pc->ult,dato,ini);
    if((fin = tam-ini))
    {
        memcpy(pc->vec,(char*)dato + ini,fin);
        pc->ult = fin;
    }
    else
        pc->ult += ini;

    pc->tamDisp -= (tam + sizeof(size_t));

    return 1;
}

int sacar_de_cola(tCola* pc, void* dato, size_t tam)
{
    size_t ini,fin,tamDato;

    if(pc->tamDisp == TAM_COLA)
        return 0; //COLA VACIA

    if((ini = MIN(TAM_COLA-pc->pri,sizeof(size_t))))
        memcpy(&tamDato,pc->vec + pc->pri,ini);
    if((fin = sizeof(size_t) - ini))
    {
        memcpy((char*)&tamDato+ini,pc->vec,fin);
        pc->pri = fin;
    }
    else
        pc->pri += sizeof(size_t);

    if((ini = MIN(TAM_COLA-pc->pri,tamDato)))
        memcpy(dato,pc->vec + pc->pri,MIN(tam,ini));
    if((fin = tamDato - ini) && tam>ini)
    {
        memcpy((char*)dato + ini, pc->vec,MIN(fin,tam-ini));
        pc->pri = fin;
    }
    else
        pc->pri += tamDato;

    pc->tamDisp += (sizeof(size_t) + tamDato);

    return 1;
}

int ver_frente_cola(const tCola* pc, void* dato, size_t tam)
{
    size_t ini,fin,tamDato;
    unsigned pri;

    if(pc->tamDisp == TAM_COLA)
        return 0; //COLA VACIA

    if((ini = MIN(TAM_COLA-pc->pri,sizeof(size_t))))
        memcpy(&tamDato,pc->vec + pc->pri,ini);
    if((fin = sizeof(size_t) - ini))
    {
        memcpy((char*)&tamDato+ini,pc->vec,fin);
        pri = fin;
    }
    else
        pri = pc->pri + sizeof(size_t);

    if((ini = MIN(TAM_COLA-pri,tamDato)))
        memcpy(dato,pc->vec + pri,MIN(tam,ini));
    if((fin = tamDato - ini) && tam>ini)
        memcpy((char*)dato + ini, pc->vec,MIN(fin,tam-ini));

    return 1;
}

int cola_llena(const tCola* pc, size_t tam)
{
    if(pc->tamDisp < (tam + sizeof(size_t)))
        return 1;
    return 0;
}

int cola_vacia(const tCola* pc)
{
    if(pc->tamDisp == TAM_COLA)
        return 1;
    return 0;
}

void vaciar_cola(tCola* pc)
{
    pc->pri = 0;
    pc->ult = 0;
    pc->tamDisp = TAM_COLA;
}

#endif // USAR_COLA_ESTATICA

#ifdef USAR_COLA_DINAMICA
///PRIMITIVAS COLA DINÁMICA

void crear_cola(tCola* pc)
{
    pc->pri = NULL;
    pc->ult = NULL;
}

int poner_en_cola(tCola* pc, const void* dato, size_t tam)
{
    tNodo* nue;

    nue = malloc(sizeof(tNodo));
    if(!nue)
        return 0; //SIN MEMORIA, COLA LLENA
    nue->info = malloc(tam);
    if(!nue->info)
    {
        free(nue);
        return 0; //SIN MEMORIA, COLA LLENA
    }
    nue->tamInfo = tam;
    nue->sig = NULL;
    memcpy(nue->info,dato,tam);
    if(!pc->pri)
        pc->pri = nue;
    else
        pc->ult->sig = nue;
    pc->ult = nue;

    return 1;
}

int sacar_de_cola(tCola* pc, void* dato, size_t tam)
{
    tNodo* elim;

    if(!pc->pri)
        return 0; //COLA VACIA

    elim = pc->pri;
    memcpy(dato,elim->info,MIN(elim->tamInfo,tam));
    pc->pri = elim->sig;
    if(!pc->pri)
        pc->ult = NULL;
    free(elim->info);
    free(elim);

    return 1;
}

int ver_frente_cola(const tCola* pc, void* dato, size_t tam)
{
    tNodo* frente;
    if(!pc->pri)
        return 0; //COLA VACIA
    frente = pc->pri;
    memcpy(dato,frente->info,MIN(tam,frente->tamInfo));

    return 1;
}

int cola_llena(const tCola* pc, size_t tam)
{
    (void)pc;
    void* nodo,
        * info;
    nodo = malloc(sizeof(tNodo));
    if(!nodo)
        return 1; //SIN MEMORIA, COLA LLENA
    info = malloc(tam);
    free(nodo);
    free(info);

    return !info;
}

int cola_vacia(const tCola* pc)
{
    if(!pc->pri)
        return 1;
    return 0;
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
#endif // USAR_COLA_DINAMICA

#ifdef USAR_LISTA_SIMPLE
///PRIMITIVAS LISTA SIMPLEMENTE ENLAZADA

void crear_lista(tLista* pl)
{
    *pl = NULL;
}

int insertar_primero_lista(tLista* pl, const void* dato, size_t tam)
{
    tNodo* nue;

    nue = malloc(sizeof(tNodo));
    if(!nue)
        return 0; //SIN MEMORIA
    nue->info = malloc(tam);
    if(!nue->info)
    {
        free(nue);
        return 0; //SIN MEMORIA
    }
    memcpy(nue->info,dato,tam);
    nue->tamInfo = tam;
    nue->sig = *pl;
    *pl = nue;

    return 1;
}

int insertar_ordenado_lista(tLista* pl, const void* dato, size_t tam, int cmp(const void*,const void*))
{
    tNodo* nue;
    int rcmp;

    while(*pl && (rcmp = cmp(dato,(*pl)->info)) > 0)
        pl = &(*pl)->sig;

    if(*pl && !rcmp)
        return 0; //DUPLICADO

    nue = malloc(sizeof(tNodo));
    if(!nue)
        return 0; //SIN MEMORIA
    nue->info = malloc(tam);
    if(!nue->info)
    {
        free(nue);
        return 0; //SIN MEMORIA
    }
    memcpy(nue->info,dato,tam);
    nue->tamInfo = tam;
    nue->sig = *pl;
    *pl = nue;

    return 1;
}

int sacar_de_lista(tLista* pl, void* dato, size_t tam, int cmp(const void*,const void*))
{
    tNodo* elim;

    while(*pl && cmp(dato,(*pl)->info))
        pl = &(*pl)->sig;

    if(!*pl)
        return 0; //NO ENCONTRADO
    elim = *pl;
    *pl = elim->sig;
    memcpy(dato,elim->info,MIN(tam,elim->tamInfo));
    free(elim->info);
    free(elim);

    return 1;
}

int lista_llena(const tLista* pl, size_t tam)
{
    (void)pl;
    void* nodo,
        * info;

    nodo = malloc(sizeof(tNodo));
    if(!nodo)
        return 1; //SIN MEMORIA, LISTA LLENA
    info = malloc(tam);
    free(nodo);
    free(info);

    return !info;
}

int lista_vacia(const tLista* pl)
{
    if(!*pl)
        return 1;
    return 0;
}

void vaciar_lista(tLista* pl)
{
    tNodo* elim;

    while(*pl)
    {
        elim = *pl;
        *pl = elim->sig;
        free(elim->info);
        free(elim);
    }
}

tNodo** buscar_nodo_menor(tLista* pl, int cmp(const void*,const void*))
{
    tNodo** menor = pl;

    pl = &(*pl)->sig;
    while(*pl)
    {
        if(cmp((*pl)->info,(*menor)->info) < 0)
            menor = pl;
        pl = &(*pl)->sig;
    }
    return menor;
}

void reubicar_nodo_menor(tLista* pl, tLista* menor)
{
    tNodo* aux = *menor;
    *menor = (aux)->sig;
    aux->sig = *pl;
    *pl = aux;
}

void ordenar_seleccion_lista(tLista* pl, int cmp(const void*,const void*))
{
    tNodo** menor;

    while(*pl)
    {
        menor = buscar_nodo_menor(pl,cmp);
        if(menor != pl)
            reubicar_nodo_menor(pl,menor);
        pl = &(*pl)->sig;
    }
}

void map(tLista* pl, void accion(void*, void*), void* param)
{
    while(*pl)
    {
        accion((*pl)->info,param);
        pl = &(*pl)->sig;
    }
}

#endif // USAR_LISTA_SIMPLE

void crear_arbol(tArbol* pa)
{
    *pa = NULL;
}

int poner_en_arbol(tArbol* pa, const void* dato, size_t tam, int cmp(const void*,const void*))
{
    int rcmp;
    tNodoArbol* nue;

    while(*pa)
    {
        if((rcmp = cmp(dato,(*pa)->info)) < 0)
            pa = &(*pa)->izq;
        else if(rcmp > 0)
            pa = &(*pa)->der;
        else
            return 0; //DUPLICADO
    }
    nue = malloc(sizeof(tNodoArbol));
    if(!nue)
        return 0; //SIN MEMORIA
    nue->info = malloc(tam);
    if(!nue->info)
    {
        free(nue);
        return 0; //SIN MEMORIA
    }
    nue->tamInfo = tam;
    nue->izq = NULL;
    nue->der = NULL;
    memcpy(nue->info,dato,tam);
    *pa = nue;

    return 1;
}

tNodoArbol** buscar_nodo(const tArbol* pa, const void* dato, int cmp(const void*,const void*))
{
    int rcmp;

    while(*pa)
    {
        if((rcmp = cmp(dato,(*pa)->info)) < 0)
            pa = &(*pa)->izq;
        else if(rcmp > 0)
            pa = &(*pa)->der;
        else
            return (tNodoArbol**)pa;
    }
    return NULL;
}

tNodoArbol** buscar_nodo_menor_arbol(const tArbol* pa)
{
    if(!*pa)
        return NULL;
    while((*pa)->izq)
        pa = &(*pa)->izq;
    return (tArbol*)pa;
}

tNodoArbol** buscar_nodo_mayor_arbol(const tArbol* pa)
{
    if(!*pa)
        return NULL;
    while((*pa)->der)
        pa = &(*pa)->der;
    return (tArbol*)pa;
}

int altura_arbol(const tArbol* pa)
{
    int alt_izq, alt_der;

    if(!*pa)
        return 0;

    alt_izq = altura_arbol(&(*pa)->izq);
    alt_der = altura_arbol(&(*pa)->der);

    return ((alt_izq > alt_der ? alt_izq : alt_der) + 1);
}

int eliminar_raiz(tArbol* pa)
{
    tNodoArbol** remp;
    tNodoArbol* elim;
    if(!*pa)
        return 0; //ARBOL VACIO
    free((*pa)->info);

    if(!(*pa)->izq && !(*pa)->der)
    {
        free(*pa);
        *pa = NULL;
        return 1; //ELIMINE UN NODO HOJA
    }

    remp = altura_arbol(&(*pa)->izq) > altura_arbol(&(*pa)->der) ?
           buscar_nodo_mayor_arbol(&(*pa)->izq) :
           buscar_nodo_menor_arbol(&(*pa)->der);
    elim = *remp;
    (*pa)->info = elim->info;
    *remp = elim->der ? elim->der : elim->izq;
    free(elim);

    return 1;
}

int sacar_de_arbol(tArbol* pa, void* dato, size_t tam, int cmp(const void*,const void*))
{
    tNodoArbol** elim;

    if(!(elim = buscar_nodo(pa,dato,cmp)))
        return 0; //NO ENCONTRADO;
    memcpy(dato,(*elim)->info,MIN((*elim)->tamInfo,tam));
    return eliminar_raiz(elim);
}

void recorrer_en_orden_rec(tArbol* pa, unsigned n, void* params, void accion(void*,void*,size_t,unsigned))
{
    if(!*pa)
        return;

    recorrer_en_orden_rec(&(*pa)->izq, n+1, params, accion);
    accion((*pa)->info,params,(*pa)->tamInfo,n);
    recorrer_en_orden_rec(&(*pa)->der, n+1, params, accion);
}

void recorrer_en_orden(tArbol* pa, void* params, void accion(void*,void*,size_t,unsigned))
{
    recorrer_en_orden_rec(pa,0,params,accion);
}

int arbol_vacio(const tArbol* pa)
{
    if(!*pa)
        return 1;
    return 0;
}

void vaciar_arbol(tArbol* pa)
{
    if(!*pa)
        return;
    vaciar_arbol(&(*pa)->izq);
    vaciar_arbol(&(*pa)->der);
    free((*pa)->info);
    free(*pa);
    *pa = NULL;
}



