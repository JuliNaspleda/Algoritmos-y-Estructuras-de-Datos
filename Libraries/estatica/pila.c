#include "pila.h"
#define MIN(x,y) ((x)<=(y)?(x):(y))

void crear_pila(t_pila* pp)//pp: puntero a pila
{
    pp->tope=TAM_PILA;//pila vacia
}

int poner_en_pila(t_pila* pp, const void* dato, size_t tam)//push
{
    if(pp->tope<tam+sizeof(size_t))
        return PILA_LLENA;

    pp->tope-=tam;
    memcpy(pp->vec + pp->tope,dato,tam);//copio el contenido
    pp->tope-=sizeof(size_t);
    memcpy(pp->vec + pp->tope,&tam,sizeof(size_t));//copio el tama�o del contenido

    return OK;
}

int sacar_de_pila(t_pila* pp, void* dato, size_t tam)//pop
{
    size_t tam_dato_pila;

    if(pp->tope==TAM_PILA)
        return PILA_VACIA;

    memcpy(&tam_dato_pila,pp->vec + pp->tope,sizeof(size_t));
    pp->tope+=sizeof(size_t);
    memcpy(dato,pp->vec + pp->tope,MIN(tam,tam_dato_pila));
    pp->tope+=tam_dato_pila;

    return OK;
}

int ver_tope_pila(t_pila* pp, void* dato, size_t tam)
{
    size_t tam_dato_pila;

    if(pp->tope==TAM_PILA)
        return PILA_VACIA;

    memcpy(&tam_dato_pila,pp->vec + pp->tope,sizeof(size_t));
    memcpy(dato,pp->vec + pp->tope + sizeof(size_t),MIN(tam,tam_dato_pila));

    return OK;
}

int pila_vacia(const t_pila* pp)
{
    if(pp->tope==TAM_PILA)
        return 1;

    return 0;
}

int pila_llena(const t_pila* pp, size_t tam)
{
    if(pp->tope < tam+sizeof(size_t))
        return 1;

    return 0;
}

void vaciar_pila(t_pila* pp)
{
    pp->tope=TAM_PILA;
}
