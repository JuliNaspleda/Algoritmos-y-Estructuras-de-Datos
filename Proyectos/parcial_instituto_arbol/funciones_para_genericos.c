#include "funciones_para_genericos.h"
#include <stdio.h>

void printAlumno(void* a, void* params)
{
    (void)params;
    tAlumno* alumno = (tAlumno*)a;
    printf("%d|%s|%c\n",alumno->dni,alumno->nombre,alumno->estado);
}

void printIndice(void* a, void* params)
{
    (void)params;
    tRegistroIndice* registro = (tRegistroIndice*)a;
    printf("%d|%d\n",registro->pos,registro->dni);
}

int cmpDni(const void* a,const void* b)
{
    tRegistroIndice* pa = (tRegistroIndice*)a;
    tRegistroIndice* pb = (tRegistroIndice*)b;

    return (pa->dni - pb->dni);
}

void accion_grabar_indice(void* registro, void* pf)
{
    fwrite(registro,sizeof(tRegistroIndice),1,pf);
}
