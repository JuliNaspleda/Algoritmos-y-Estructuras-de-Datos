#include "cola.h"
#include <string.h>
#define MIN(x,y) ((x)<(y) ? (x) : (y))

void crear_cola(tCola* pc)//pc: puntero a cola
{
    pc->pri = 0;
    pc->ult = 0;
    pc->tamDisp = TAM_COLA;
}

int poner_en_cola(tCola* pc,const void* dato, size_t tam)//entra al final
{
    size_t ini,fin;

    if(tam+sizeof(size_t)>pc->tamDisp)
        return 0; //cola llena
    if((ini = MIN(TAM_COLA - pc->ult, sizeof(size_t))))
        memcpy(pc->vec+pc->ult,&tam,ini);
    if((fin = sizeof(size_t)-ini))
    {
        memcpy(pc->vec,((char*)&tam)+ini,fin);
        pc->ult = fin;
    }
    else
        pc->ult+=ini;
    if((ini = MIN(TAM_COLA-pc->ult,tam)))
        memcpy(pc->vec+pc->ult,dato,ini);
    if((fin = tam-ini))
    {
        memcpy(pc->vec,((char*)dato)+ini,fin);
        pc->ult = fin;
    }
    else
        pc->ult+=ini;
    pc->tamDisp-=(tam+sizeof(size_t));

    return 1;
}

int sacar_de_cola(tCola* pc, void* dato, size_t tam)//saco el primero
{
    size_t ini,fin,tamDato;

    if(pc->tamDisp==TAM_COLA)
        return 0; //cola vacia
    if((ini = MIN(TAM_COLA-pc->pri,sizeof(size_t))))
        memcpy(&tamDato,pc->vec+pc->pri,ini);
    if((fin = sizeof(size_t)-ini))
    {
        memcpy(((char*)&tamDato)+ini,pc->vec,fin);
        pc->pri = fin;
    }
    else
        pc->pri+=ini;
    if((ini = MIN(TAM_COLA-pc->pri,tamDato)))
        memcpy(dato,pc->vec+pc->pri,MIN(ini,tam));
    if((fin = tamDato-ini) && tam>ini)
    {
        memcpy(((char*)dato)+ini,pc->vec,MIN(fin,tam-ini));
        pc->pri = fin;
    }
    else
        pc->pri+=ini;
    pc->tamDisp+=(tamDato+sizeof(size_t));

    return 1;
}

int ver_frente_cola(const tCola* pc, void* dato, size_t tam)
{
    size_t ini,fin,tamDato,pri/*primero de la cola*/;

    if(pc->tamDisp==TAM_COLA)
        return 0; //pila vacía
    if((ini = MIN(TAM_COLA-pc->pri,sizeof(size_t))))
        memcpy(&tamDato,pc->vec+pc->pri,ini);
    if((fin = sizeof(size_t)-ini))
    {
        memcpy(((char*)&tamDato)+ini,pc->vec,fin);
        pri=fin;
    }
    else
        pri=pc->pri+ini;
    if((ini = MIN(TAM_COLA-pri,tamDato)))
        memcpy(dato,pc->vec+pri,MIN(tam,ini));
    if((fin = tamDato-ini) && tam>ini)
        memcpy(((char*)dato)+ini,pc->vec,MIN(tam-ini,fin));
    return 1;
}

int cola_llena(const tCola* pc, size_t tam)
{
    if(tam+sizeof(size_t)>pc->tamDisp)
        return 1;
    return 0;
}

int cola_vacia(const tCola* pc)
{
    if(pc->tamDisp==TAM_COLA)
        return 1;
    return 0;
}

void vaciar_cola(tCola* pc)
{
    pc->pri = 0;
    pc->ult = 0;
    pc->tamDisp = TAM_COLA;
}
