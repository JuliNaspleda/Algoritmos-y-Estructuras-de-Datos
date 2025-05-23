#include "lista.h"
#define MIN(x,y) ((x)>=(y)?(x):(y))

tLista* buscar_nodo_menor(tLista* pl, int cmp(const void*,const void*));
void reubicar_menor(tLista* pl, tLista* menor);

void crear_lista(tLista* pl)
{
    *pl = NULL;
}

int poner_primero_lista(tLista* pl, const void* dato, size_t tam)
{
    tNodo* nue = malloc(sizeof(tNodo));
    if(!nue)
        return 0; //lista llena
    nue->info = malloc(tam);
    if(!nue->info)
    {
        free(nue);
        return 0;
    }
    memcpy(nue->info,dato,tam);
    nue->tamInfo = tam;
    nue->sig = *pl;
    *pl = nue;
    return 1;
}

int sacar_primero_lista(tLista* pl, void* dato, size_t tam)
{
    tNodo* elim = *pl;
    if(!elim)
        return 0; //lista vacía
    memcpy(dato,elim->info,MIN(tam,elim->tamInfo));
    *pl = elim->sig;
    free(elim->info);
    free(elim);
    return 1;
}

int sacar_ultimo_lista(tLista* pl, void* dato, size_t tam)
{
    tNodo* elim;
    if(!*pl)
        return 0; //lista vacia

    while((*pl)->sig)
        pl = &(*pl)->sig;
    elim = *pl;
    memcpy(dato,elim->info,MIN(tam,elim->tamInfo));
    *pl = elim->sig; //elim->sig es NULL
    free(elim->info);
    free(elim);
    return 1;
}

int poner_ultimo_lista(tLista* pl, const void* dato, size_t tam)
{
    tNodo* nue = malloc(sizeof(tNodo));
    if(!nue)
        return 0; //lista llena
    nue->info = malloc(tam);
    if(!nue->info)
    {
        free(nue);
        return 0; //lista llena
    }
    while(*pl)
        pl = &(*pl)->sig;
    memcpy(nue->info,dato,tam);
    nue->tamInfo = tam;
    nue->sig = *pl;//aca *pl es NULL
    *pl = nue;
    return 1;
}

int poner_pos_lista(tLista* pl, const void* dato, size_t tam, unsigned pos)
{
    tNodo* nue;

    while(*pl && pos)
    {
        pl = &(*pl)->sig;
        pos--;
    }
    if(pos)
        return 0; //pos invalida, se pasa de la cant de nodos de mi lista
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
    nue->sig = *pl;
    *pl = nue;
    return 1;
}

int poner_orden_lista(tLista* pl, const void* dato, size_t tam, int cmp(const void*,const void*))
{
    int comp;
    tNodo* nue;

    while(*pl && (comp = cmp(dato,(*pl)->info))>0)
        pl = &(*pl)->sig;
/*
    if(*pl && !comp)
        return 0; //DUPLICADO, NO LO INGRESO
*/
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
    nue->sig = *pl;
    *pl = nue;
    return 1;
}

int sacar_elem_lista(tLista* pl, void* dato, size_t tam, int cmp(const void*, const void*))
{
    tNodo* elim;

    while(*pl && (cmp(dato,(*pl)->info)))
        pl = &(*pl)->sig;

    if(!*pl)
        return 0; //nodo a eliminar inexistente
    elim = *pl;
    memcpy(dato,elim->info,MIN(tam,elim->tamInfo));
    *pl = elim->sig;
    free(elim->info);
    free(elim);

    return 1;
}

int sacar_elem_ord_lista(tLista* pl, void* dato, size_t tam, int cmp(const void*,const void*))//hace lo mismo que la anterior pero
{                                                                                             //se usa para listas ordenadas
    tNodo* elim;
    int comp;

    while(*pl && (comp = cmp(dato,(*pl)->info))>0)
        pl = &(*pl)->sig;

    if(!*pl || comp)//si comp no es =0 no lo encontró
        return 0; //nodo a eliminar inexistente
    elim = *pl;
    memcpy(dato,elim->info,MIN(tam,elim->tamInfo));
    *pl = elim->sig;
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
    (void)pl;
    void* info;
    void* nodo = malloc(sizeof(tNodo));
    if(!nodo)
        return 1;
    info = malloc(tam);
    free(nodo);
    free(info);

    return !info;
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

void ordenar_sel_lista(tLista* pl, int cmp(const void*,const void*))
{
    tLista* menor;

    while(*pl)
    {
        menor = buscar_nodo_menor(pl,cmp);
        if(menor!=pl)
            reubicar_menor(pl,menor);
        pl = &(*pl)->sig;
    }
}

tLista* buscar_nodo_menor(tLista* pl, int cmp(const void*,const void*))
{
    const tLista* menor = pl;

    while(*pl)
    {
        if(cmp((*menor)->info,(*pl)->info)>0)
            menor = pl;
        pl = &(*pl)->sig;
    }
    return (tLista*)menor;
}

void reubicar_menor(tLista* pl, tLista* menor)
{
    tNodo* aux = *menor;
    *menor = aux->sig;
    aux->sig = *pl;
    *pl = aux;
}

void map(tLista* pl, void accion(void*,void*), void* param)
{
//recorrer la lista y hacer algo con cada elemento
    while(*pl)
    {
        accion((*pl)->info,param);
        pl = &(*pl)->sig;
    }
}

void filter(tLista* pl, int cond(const void*,void*), void* param)
{
//elimina todos los nodos que no cumplan con la condición
    tNodo* elim;

    while(*pl)
    {
        if(!cond((*pl)->info,param))
        {
            elim = *pl;
            *pl = elim->sig;
            free(elim->info);
            free(elim);
        }
        else
            pl = &(*pl)->sig;
    }
}

void* reduce(tLista* pl, void* reduc,void accion(const void*,void*,void*),void* param)
{
//que me devuelva algo por recorrer la lista
    while(*pl)
    {
        accion((*pl)->info,reduc,param);
        pl = &(*pl)->sig;
    }
    return reduc;
}

void eliminar_duplicados(tLista* pl, int cmp(const void*,const void*))
{
    tLista* plec;
    tNodo* elim;

    while(*pl)
    {
        plec = &(*pl)->sig;
        while(*plec)
        {
            if(cmp((*pl)->info,(*plec)->info)==0)
            {
                elim = *plec;
                *plec = elim->sig;
                free(elim->info);
                free(elim);
            }
            else
                plec = &(*plec)->sig;
        }
        pl = &(*pl)->sig;
    }
}

void eliminar_todos_duplicados(tLista* pl, int cmp(const void*,const void*))
{
    tLista* plec;
    tNodo* elim;
    int cont;

    while(*pl)
    {
        cont = 0;
        plec = &(*pl)->sig;
        while(*plec)
        {
            if(cmp((*pl)->info,(*plec)->info)==0)
            {
                cont++;
                elim = *plec;
                *plec = elim->sig;
                free(elim->info);
                free(elim);
            }
            else
                plec = &(*plec)->sig;
        }
        if(cont)
        {
            elim = *pl;
            *pl = elim->sig;
            free(elim->info);
            free(elim);
        }
        else
            pl = &(*pl)->sig;
    }
}

//siempre debo recorrer desde el principio de la lista y ver si hay duplicados.
//en caso de haber, dejo de recorrer y avanzo el puntero
void eliminar_no_duplicados(tLista* pl, int cmp(const void*,const void*))
{
    tNodo* elim;
    tLista* plec;
    tLista* pini = pl;
    int cont;

    while(*pl)
    {
        cont = 0;
        plec = pini;
        while(!cont && *plec)
        {
            if(pl!=plec && cmp((*pl)->info,(*plec)->info)==0) //importante no comparar por si mismo
                cont++;
            else
                plec = &(*plec)->sig;
        }
        if(!cont)
        {
            elim = *pl;
            *pl = elim->sig;
            free(elim->info);
            free(elim);
        }
        else
            pl = &(*pl)->sig;
    }
}

int poner_orden_menores_lista(tLista* pl, const void* dato, size_t tam, int cmp(const void*,const void*))
{
//admite duplicados, pero, si es mayor al ultimo, no ingresa a la lista.
    int comp;
    tNodo* nue;

    while(*pl && (comp = cmp(dato,(*pl)->info))>=0)
        pl = &(*pl)->sig;

    if(!*pl)
        return 0; //MAYOR O IGUAL AL ULTIMO, NO LO INGRESO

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
    nue->sig = *pl;
    *pl = nue;
    return 1;
}
/*
int insertar_top_n(tLista* pl, const void* dato, size_t tam, int cmp(const void*,const void*),unsigned n)
{
    unsigned cont = 0;
    tNodo* nue = NULL,
         * elim;

    while(*pl && cont<n)
    {
        if(!nue && cmp(dato,(*pl)->info)>0)
        {
            nue = malloc(sizeof(tNodo));
            if(!nue)
                return 0; //no hay espacio en memoria
            nue->info = malloc(tam);
            if(!nue->info)
            {
                free(nue);
                return 0; //no hay espacio en memoria
            }
            memcpy(nue->info,dato,tam);
            nue->tamInfo = tam;
            nue->sig = *pl;
            *pl = nue;
        }
        pl = &(*pl)->sig;
        cont++;
    }
    if(!nue && cont<n)//todavia no inserte el dato y el top tiene espacio
    {
        nue = malloc(sizeof(tNodo));
        if(!nue)
            return 0; //no hay espacio en memoria
        nue->info = malloc(tam);
        if(!nue->info)
        {
            free(nue);
            return 0; //no hay espacio en memoria
        }
        memcpy(nue->info,dato,tam);
        nue->tamInfo = tam;
        nue->sig = *pl;
        *pl = nue;
    }
    else if(*pl && cont == n)//inserte un dato y debo eliminar el ultimo para no pasarme del limite del top
    {
        elim = *pl;
        *pl = elim->sig;
        free(elim->info);
        free(elim);
    }
    if(nue)
        return 1;
    return 0;
}
*/
int insertar_top_n(tLista* pl, const void* dato, size_t tam, int cmp(const void*,const void*),unsigned n)
{
    tNodo* nue,
         * elim;

    while((*pl) && cmp(dato,(*pl)->info) <= 0)
    {
        n--;
        pl = &(*pl)->sig;
    }
    if(!n)
        return 0; //NO ENTRA EN EL TOP
    //INSERTO EL ELEMENTO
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
    //SIGO RECORRIENDO PARA VER SI EL TOP SE DESBORDO
    while((*pl)->sig)
    {
        n--;
        pl = &(*pl)->sig;
    }
    if(!n)
    {
        elim = *pl;
        *pl = NULL;
        free(elim->info);
        free(elim);
    }
    return 1;
}

int insertar_en_podio(tLista* pl, void* dato, size_t tam, int cmp(const void*,const void*))
{
    int comp, pos = 1;
    unsigned cont = 1;
    tNodo* nue = NULL,
         * elim,
         * actual;
    while(*pl && pos<=3)
    {
        actual = *pl;
        if(!nue && (comp=cmp(actual->info,dato))<0)
        {
            nue = malloc(sizeof(tNodo));
            if(!nue)
                return 0;
            nue->info = malloc(tam);
            if(!nue->info)
            {
                free(nue);
                return 0;
            }
            memcpy(nue->info,dato,tam);
            nue->tamInfo = tam;
            nue->sig = *pl;
            *pl = nue;
            cont++;
            pl = &(*pl)->sig;
        }
        else do
        {
            cont++;
            pl = &(*pl)->sig;
        }while(*pl && (comp=cmp(actual->info,(*pl)->info))==0);
        if(comp)
            pos=cont;
    }
    if(!nue && ((cont<3) ||  !cmp(actual->info,dato)))//si todavia no lo inserte y hay lugar en el podio,
    {                                                 //o no lo inserte y empata con el ultimo
        nue = malloc(sizeof(tNodo));
        if(!nue)
            return 0;
        nue->info = malloc(tam);
        if(!nue->info)
        {
            free(nue);
            return 0;
        }
        memcpy(nue->info,dato,tam);
        nue->tamInfo = tam;
        nue->sig = *pl;
        *pl = nue;
    }
    else if(*pl && pos>3) //elimino los que ya no pertenecen al podio
    {
        while(*pl)
        {
            elim = *pl;
            *pl = elim->sig;
            free(elim->info);
            free(elim);
        }
    }
    if(nue)
        return 1;
    return 0;
}

void rmap(const tLista* pl, void accion(void*,void*),void* param)
{
    if(!*pl)
        return;
    rmap(&(*pl)->sig,accion,param);
    accion((*pl)->info,param);
}
