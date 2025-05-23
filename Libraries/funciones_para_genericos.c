#include "funciones_para_genericos.h"
#include <string.h>

int cmpint(const void* a, const void* b)
{
    int* pa = (int*)a;
    int* pb = (int*)b;

    return (*pa)-(*pb);
}

void printInt(void* elem, void* param)
{
    int* pnum = (int*)elem;
    (void)param;
    printf("%d  ",*pnum);
}

int divisible_por(const void* elem, void* num)//funcion para filter
{
    int* pelem = (int*)elem;
    int* pnum = (int*)num;

    if((*pelem)%(*pnum)==0)
        return 1;
    return 0;
}

void acumular_enteros(const void* elem, void* reduc, void* param)//funcion para reduce
{
    (void)param;
    (*(int*)reduc)+=(*(int*)elem);
}

int leer_desde_vec(void* info, void* vec, unsigned pos, size_t tam)
{
    memcpy(info,(char*)vec+(pos*tam),tam);
    return 1;
}

int leer_desde_archivo(void* info, void* pf, unsigned pos, size_t tam)
{
    fseek(pf,pos*tam,SEEK_SET);
    return ((int)fread(info,tam,1,pf) != EOF);
}
