#include "arbol.h"
#include <string.h>
#include "../funciones_para_genericos.h"

#define MIN(x,y) ((x)<=(y)?(x):(y))

void crear_arbol(tArbol* pa)//ARBOL BINARIO DE BUSQUEDA
{
    *pa = NULL;
}

int poner_en_arbol(tArbol* pa, const void* dato, size_t tam, int cmp(const void*, const void*))
{
    tNodoArbol* nue;
    int rcmp;

    if(*pa)
    {
        if((rcmp = cmp(dato,(*pa)->info)) > 0)//muevo el puntero al hijo derecho y llamo recursivamente
            return poner_en_arbol(&(*pa)->der,dato,tam,cmp);
        else if(rcmp < 0)//muevo el puntero al hijo izquierdo y llamo recursivamente
            return poner_en_arbol(&(*pa)->izq,dato,tam,cmp);
        else
            return 0; //duplicado
    }
    else
    {
        nue = malloc(sizeof(tNodoArbol));
        if(!nue)
            return 0; //sin memoria
        nue->info = malloc(tam);
        if(!nue->info)
        {
            free(nue);
            return 0; //sin memoria
        }
        nue->tamInfo = tam;
        memcpy(nue->info,dato,tam);
        nue->izq = NULL;
        nue->der = NULL;
        *pa = nue;

        return 1;
    }
}

int poner_en_arbol_iterativo(tArbol* pa, const void* dato, size_t tam, int cmp(const void*, const void*))
{
    tNodoArbol* nue;
    int rcmp;

    while(*pa)
    {
        if((rcmp = cmp(dato,(*pa)->info)) > 0)//muevo el puntero al hijo derecho
            pa = &(*pa)->der;
        else if(rcmp < 0)//muevo el puntero al hijo izquierdo
            pa = &(*pa)->izq;
        else
            return 0; //duplicado
    }
    nue = malloc(sizeof(tNodoArbol));
    if(!nue)
        return 0; //sin memoria
    nue->info = malloc(tam);
    if(!nue->info)
    {
        free(nue);
        return 0; //sin memoria
    }
    nue->tamInfo = tam;
    memcpy(nue->info,dato,tam);
    nue->izq = NULL;
    nue->der = NULL;
    *pa = nue;

    return 1;

}

tNodoArbol** buscar_nodo(const tArbol* pa, const void* dato, int cmp(const void*, const void*))
{
    int rcmp;
    while(*pa && (rcmp = cmp(dato,(*pa)->info)))
    {
        if(rcmp > 0)
            pa = &(*pa)->der;
        else
            pa = &(*pa)->izq;
    }
    if(!*pa)
        return NULL;
    return (tNodoArbol**)pa;
}

tNodoArbol** buscar_nodo_mayor(const tArbol* pa)
{
    while((*pa)->der)
        pa = &(*pa)->der;
    return (tNodoArbol**) pa;
}

tNodoArbol** buscar_nodo_menor(const tArbol* pa)
{
    while((*pa)->izq)
        pa = &(*pa)->izq;
    return (tNodoArbol**) pa;
}

int eliminar_raiz_arbol(tArbol* pa)
{
    tNodoArbol** remp; //puntero a puntero a nodo que reemplazara a la raiz
    tNodoArbol* elim;  //puntero a nodo que reemplazara a la raiz

    if(!*pa)
        return 0; //arbol vacio
    free((*pa)->info);

    if(!(*pa)->izq && !(*pa)->der)
    {
        free(*pa);
        *pa = NULL;
        return 1; //elimine una hoja
    }
    remp = altura_arbol(&(*pa)->izq) > altura_arbol(&(*pa)->der) ?
           buscar_nodo_mayor(&(*pa)->izq) :
           buscar_nodo_menor(&(*pa)->der);

    elim = *remp;
    (*pa)->info = elim->info;
    (*pa)->tamInfo = elim->tamInfo;
    *remp = elim->izq ? elim->izq : elim->der;
    free(elim);

    return 1;
}

int sacar_de_arbol(tArbol* pa, void* dato, size_t tam, int cmp(const void*, const void*))
{
    if(!(pa = buscar_nodo(pa,dato,cmp)))
        return 0; //nodo no encontrado
    memcpy(dato,(*pa)->info,MIN(tam,(*pa)->tamInfo));
    return eliminar_raiz_arbol(pa);
}

int buscar_en_arbol(tArbol* pa, void* dato, size_t tam, int cmp(const void*, const void*))
{
    if(!(pa = buscar_nodo(pa,dato,cmp)))
        return 0; //nodo no encontrado
    memcpy(dato,(*pa)->info,MIN(tam,(*pa)->tamInfo));
    return 1;
}

void recorrer_preorden_simple(tArbol* pa, void accion(void*, void*), void* param)
{
    if(!*pa)
        return;
    accion((*pa)->info,param);
    recorrer_preorden_simple(&(*pa)->izq,accion,param);
    recorrer_preorden_simple(&(*pa)->der,accion,param);
}

void recorrer_inorden_simple(tArbol* pa, void accion(void*, void*), void* param)
{
    if(!*pa)
        return;
    recorrer_inorden_simple(&(*pa)->izq,accion,param);
    accion((*pa)->info,param);
    recorrer_inorden_simple(&(*pa)->der,accion,param);
}

void recorrer_posorden_simple(tArbol* pa, void accion(void*, void*), void* param)
{
    if(!*pa)
        return;
    recorrer_posorden_simple(&(*pa)->izq,accion,param);
    recorrer_posorden_simple(&(*pa)->der,accion,param);
    accion((*pa)->info,param);
}

void recorrer_preorden_rec(tArbol* pa, void accion(void*,size_t,unsigned,void*), unsigned n, void* param)
{
    if(!*pa)
        return;
    accion((*pa)->info,(*pa)->tamInfo,n,param);
    recorrer_preorden_rec(&(*pa)->izq,accion,n+1,param);
    recorrer_preorden_rec(&(*pa)->der,accion,n+1,param);
}

void recorrer_preorden(tArbol* pa, void accion(void*,size_t,unsigned,void*),void* param)
{
    recorrer_preorden_rec(pa,accion,0,param);
}

void recorrer_inorden_rec(tArbol* pa, void accion(void*,size_t,unsigned,void*), unsigned n, void* param)
{
    if(!*pa)
        return;
    recorrer_inorden_rec(&(*pa)->izq,accion,n+1,param);
    accion((*pa)->info,(*pa)->tamInfo,n,param);
    recorrer_inorden_rec(&(*pa)->der,accion,n+1,param);
}

void recorrer_inorden(tArbol* pa, void accion(void*,size_t,unsigned,void*),void* param)
{
    recorrer_inorden_rec(pa,accion,0,param);
}

void recorrer_posorden_rec(tArbol* pa, void accion(void*,size_t,unsigned,void*), unsigned n, void* param)
{
    if(!*pa)
        return;
    recorrer_posorden_rec(&(*pa)->izq,accion,n+1,param);
    recorrer_posorden_rec(&(*pa)->der,accion,n+1,param);
    accion((*pa)->info,(*pa)->tamInfo,n,param);
}

void recorrer_posorden(tArbol* pa, void accion(void*,size_t,unsigned,void*),void* param)
{
    recorrer_posorden_rec(pa,accion,0,param);
}

unsigned altura_arbol(const tArbol* pa)
{
    unsigned altura_izq, altura_der;

    if(!*pa)
        return 0;

    altura_izq = altura_arbol(&(*pa)->izq);
    altura_der = altura_arbol(&(*pa)->der);

    return (altura_izq > altura_der ? altura_izq : altura_der) + 1;
}

unsigned cant_nodos_arbol(const tArbol* pa)
{
    if(!*pa)
        return 0;

    return cant_nodos_arbol(&(*pa)->izq) + cant_nodos_arbol(&(*pa)->der) + 1;
}

int es_completo_hasta_nivel_n(const tArbol* pa, unsigned n)
{
    if(!*pa)
        return 0;
    if(!n)
        return 1;
    return es_completo_hasta_nivel_n(&(*pa)->izq,n-1) && es_completo_hasta_nivel_n(&(*pa)->der,n-1);
}

int es_completo(const tArbol* pa)
{
    return es_completo_hasta_nivel_n(pa,altura_arbol(pa)-1);
}

int es_balanceado(const tArbol* pa)
{
    return es_completo_hasta_nivel_n(pa,altura_arbol(pa)-2);
}

int es_balanceado_AVL(const tArbol* pa)
{
    unsigned altura_izq, altura_der;

    if(!*pa)
        return 1;

    altura_izq = altura_arbol(&(*pa)->izq);
    altura_der = altura_arbol(&(*pa)->der);

    if(abs(altura_izq - altura_der) > 1)
        return 0;
    return es_balanceado_AVL(&(*pa)->izq) && es_balanceado_AVL(&(*pa)->der);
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

int cargar_desde_datos_ordenados_rec(tArbol* pa, void* vec, int linf, int lsup,
                                      size_t tam, int leer(void*,void*,unsigned,size_t))
{
    int ret,
        pmedio = (lsup + linf)/2;

    if(linf > lsup)
        return 1;

    *pa = malloc(sizeof(tNodoArbol));
    if(!*pa)
        return 0; //sin memoria
    (*pa)->info = malloc(tam);
    if(!(*pa)->info)
    {
        free(*pa);
        *pa = NULL;
        return 0; //sin memoria
    }
    if(!leer((*pa)->info,vec,pmedio,tam))
    {
        free((*pa)->info);
        free(*pa);
        *pa = NULL;
        return 0; //no se pudo leer
    }
    (*pa)->tamInfo = tam;
    (*pa)->izq = NULL;
    (*pa)->der = NULL;

    if(!(ret = cargar_desde_datos_ordenados_rec(&(*pa)->izq,vec,linf,pmedio-1,tam,leer)))
        return ret;
    return cargar_desde_datos_ordenados_rec(&(*pa)->der,vec,pmedio+1,lsup,tam,leer);
}

int cargar_desde_vec_ordenado(tArbol* pa, void* vec, unsigned ce, size_t tam)
{
    if(*pa || !vec)
        return 0;
    return cargar_desde_datos_ordenados_rec(pa,vec,0,ce-1,tam,leer_desde_vec);
}

int cargar_desde_archivo_ordenado(tArbol* pa, const char* filepath, size_t tam)
{
    int ret;
    unsigned ce;
    FILE* pf;
    if(*pa)
        return 0;//el arbol no esta vacio
    pf = fopen(filepath,"rb");
    if(!pf)
        return 0;//error al abrir el archivo
    fseek(pf,0,SEEK_END);
    ce = ftell(pf)/tam;
    ret = cargar_desde_datos_ordenados_rec(pa,pf,0,ce-1,tam,leer_desde_archivo);
    fclose(pf);
    return ret;
}
