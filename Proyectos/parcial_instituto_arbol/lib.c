#include "lib.h"
#include "funciones_para_genericos.h"
#include <string.h>

#define MIN(x,y) ((x) < (y) ? (x) : (y))

void crear_arbol(tArbol* pa)
{
    *pa = NULL;
}

int leer_desde_archivo(void* info, void* pf, int pos, size_t tam)
{
    fseek(pf,pos*tam,SEEK_SET);

    return (int)fread(info,tam,1,pf) != EOF;
}

int insertar_datos_ordenados_rec(tArbol* pa, void* pf, int linf, int lsup, size_t tam, int leer(void*, void*, int, size_t))
{
    int pmedio = (linf + lsup)/2;
    int ret;

    if(linf>lsup)
        return 1;

    *pa = malloc(sizeof(tNodoArbol));
    if(!*pa)
        return 0;
    (*pa)->info = malloc(tam);
    if(!(*pa)->info)
    {
        free(*pa);
        return 0;
    }
    (*pa)->izq = NULL;
    (*pa)->der = NULL;
    (*pa)->tamInfo = tam;
    if(!leer((*pa)->info,pf,pmedio,tam))
    {
        free((*pa)->info);
        free(*pa);
        return 0;
    }
    ret = insertar_datos_ordenados_rec(&(*pa)->izq,pf,linf,pmedio-1,tam,leer);
    if(!ret)
        return ret;
    return insertar_datos_ordenados_rec(&(*pa)->der,pf,pmedio+1,lsup,tam,leer);
}

int insertar_desde_archivo_ordenado(tArbol* pa, void* filepath, size_t tam)
{
    int ce;
    int ret;
    FILE* pf = fopen(filepath, "rb");
    if(!pf)
        return 0; //ERROR AL ABRIR EL ARCHIVO
    fseek(pf,0,SEEK_END);
    ce = ftell(pf)/tam;
    ret = insertar_datos_ordenados_rec(pa,pf,0,ce-1,tam,leer_desde_archivo);
    fclose(pf);
    return ret;
}

tNodoArbol** buscar_nodo_arbol(tArbol* pa, const void* dato, int cmp(const void*,const void*))
{
    int rcmp;

    while(*pa)
    {
        if((rcmp = cmp(dato,(*pa)->info) > 0))
            pa = &(*pa)->der;
        else if(rcmp < 0)
            pa = &(*pa)->izq;
        else
            return pa;
    }
    return NULL;
}

int altura_arbol(const tArbol* pa)
{
    int alt_izq, alt_der;

    if(!*pa)
        return 0;
    alt_izq = altura_arbol(&(*pa)->izq);
    alt_der = altura_arbol(&(*pa)->der);

    return (alt_izq > alt_der ? alt_izq : alt_der) + 1;
}

tNodoArbol** buscar_nodo_mayor(const tArbol* pa)
{
    if(!*pa)
        return NULL;

    while((*pa)->der)
        pa = &(*pa)->der;

    return (tNodoArbol**)pa;
}

tNodoArbol** buscar_nodo_menor(const tArbol* pa)
{
    if(!*pa)
        return NULL;

    while((*pa)->izq)
        pa = &(*pa)->izq;

    return (tNodoArbol**)pa;
}

int eliminar_raiz(tArbol* pa)
{
    tNodoArbol** remp;
    tNodoArbol* elim;

    free((*pa)->info);

    if(!(*pa)->izq && !(*pa)->der)
    {
        free(*pa);
        *pa = NULL;
        return 1; //ELIMINE UNA HOJA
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

int sacar_de_arbol(tArbol* pa, void* dato, size_t tam, int cmp(const void*,const void*))
{
    tNodoArbol** elim;
    if(!(elim = buscar_nodo_arbol(pa,dato,cmp)))
       return 0; //NO ENCONTRADO
    memcpy(dato,(*elim)->info,MIN(tam,(*elim)->tamInfo));
    return eliminar_raiz(elim);
}

void recorrer_en_orden(tArbol* pa, void accion(void*,void*),void* params)
{
    if(!*pa)
        return;
    recorrer_en_orden(&(*pa)->izq,accion,params);
    accion((*pa)->info,params);
    recorrer_en_orden(&(*pa)->der,accion,params);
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

int modificar_estado_alumno(char* filepath, int pos)
{
    tAlumno alumno;
    FILE* pf = fopen(filepath,"r+b");
    if(!pf)
        return 0;
    fseek(pf,pos*sizeof(tAlumno),SEEK_SET);
    fread(&alumno,sizeof(tAlumno),1,pf);
    alumno.estado = 'B';
    fseek(pf,pos*sizeof(tAlumno),SEEK_SET);
    fwrite(&alumno,sizeof(tAlumno),1,pf);
    fclose(pf);

    return 1;
}

