#include "funciones_para_genericos.h"
#include <stdio.h>

int cmpdni(const void* a, const void* b)
{
    tEmpleado* pa = (tEmpleado*)a,
             * pb = (tEmpleado*)b;

    return ((pa->dni) - (pb->dni));
}

void printEmpleado(void* info, void* param)
{
    (void)param;
    tEmpleado* empleado =(tEmpleado*) info;
    printf("%u | %s | %.2f\n",empleado->dni, empleado->nombre, empleado->sueldo);
}

void printEmpleado_arbol(void* info, void* param, size_t tam, unsigned n)
{
    (void)param;
    (void)tam;
    (void)n;
    tEmpleado* empleado =(tEmpleado*) info;
    printf("%u | %s | %.2f\n",empleado->dni, empleado->nombre, empleado->sueldo);
}
