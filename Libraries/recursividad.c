#include "recursividad.h"
#include <stdio.h>
#define AMINUS(x) (((x)>='a' && (x)<='z') ? (x) : ((x) + 'a'-'A'))
#define ESLETRA(x) ((((x)>='a' && (x)<='z') || ((x)>='A' && (x)<='Z'))? 1 : 0)
//para exponentes no negativos
int potencia(int base, int exponente)
{
    if(exponente==0)
        return 1;
    return base*potencia(base,exponente-1);
}

int producto(int num_a, int num_b)
{
    if(num_a<=1 || num_b<=1)
        return num_a*num_b;
    return num_a+producto(num_a,num_b-1);
}

void dec_a_bin(int num)
{
    if(num==0)
        return;
    dec_a_bin(num/2);
    printf("%d",num%2);
}

int ackermann(int m, int n)
{
    if(m==0)
        return n+1;
    if(n==0)
        return ackermann(m-1,1);
    return ackermann(m-1,ackermann(m,n-1));
}

int rstrlen(char* cad)
{
    if(!*cad)
        return 0;
    return 1+rstrlen(cad+1);

}

int espalindromo(char* cad)//no recursiva
{
    char* pfin = cad ? (cad + rstrlen(cad) - 1) : cad;

    while(cad<pfin && !ESLETRA(*cad))
        cad++;
    while(pfin>cad && !ESLETRA(*pfin))
        pfin--;
    while(pfin>cad && AMINUS(*cad) == AMINUS(*pfin))
    {
        cad++;
        pfin--;

        while(!ESLETRA(*cad))
            cad++;
        while(!ESLETRA(*pfin))
            pfin--;
    }
    if(cad>=pfin)
        return 1;
    return 0;
}

int _respalindromo(char* pini, char* pfin)
{
    if(pini>=pfin)
        return 1;
    if(!ESLETRA(*pini))
        return _respalindromo(pini+1,pfin);
    else if(!ESLETRA(*pfin))
        return _respalindromo(pini,pfin-1);
    else if(AMINUS(*pini) == AMINUS(*pfin))
        return _respalindromo(pini+1,pfin-1);
    else
        return 0;
}

int respalindromo(char* cad)
{
    char* pfin = cad ? (cad + rstrlen(cad) - 1) : cad;
    return _respalindromo(cad,pfin);
}

void* bsearch(const void* key,const void* vec, size_t ce, size_t tam, int cmp(const void*,const void*))
{
    void* pmedio;
    int comp;

    while(ce)
    {
        pmedio = (char*)vec+(ce/2)*tam;
        if((comp = cmp(key,pmedio))==0)
            return pmedio;
        else if(comp>0)
        {
            ce = ce-(ce/2)-1;
            vec = (char*)pmedio + tam;
        }
        else
            ce = ce/2;
    }
    return NULL;
}

void* rbsearch(const void* key,const void* vec, size_t ce, size_t tam, int cmp(const void*,const void*))
{
    void* pmedio;
    int comp;

    if(ce==0)
        return NULL;
    pmedio = (char*)vec+(ce/2)*tam;
    if((comp = cmp(key,pmedio))==0)
        return pmedio;
    else if(comp>0)
    {
        ce = ce-(ce/2)-1;
        vec = (char*)pmedio + tam;
    }
    else
        ce = ce/2;
    return rbsearch(key,vec,ce,tam,cmp);
}
