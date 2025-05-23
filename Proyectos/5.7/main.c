#include <stdio.h>
#include <stdlib.h>
#include "../../../../../../Libraries/recursividad.h"

void printPersona(void* pv);
int cmpdni(const void* a,const void* b);
void* map(void* vec, unsigned ce, unsigned size, void accion(void*));

int main()
{
    tPersona per;
    tPersona* ppersona;
    tPersona vec2[]={{41000000,"Alves","Xavi",80.00},
                     {42300321,"Fernandez","Ezequiel",70.00},
                     {43000123,"Zenon","Kevin",65.00},
                     {44391303,"Naspleda","Julian Ezequiel",62.00}};

    printf("\nTesteo con el vector de personas por DNI\n");
    per.dni=44391303;//dni de la persona que voy a buscar
    printf("DNI a encontrar: %d\n",per.dni);
    ppersona=rbsearch(&per,vec2,sizeof(vec2)/sizeof(tPersona),sizeof(tPersona),cmpdni);//BUSCO EL DNI
    map(vec2,sizeof(vec2)/sizeof(tPersona),sizeof(tPersona),printPersona);//MUESTRO EL VECTOR DE PERSONAS
    if(ppersona)
        printf("El elemento encontrado es %d %s %s %.2f\n",ppersona->dni,ppersona->apellido,ppersona->nombres,ppersona->peso);
    else
        printf("Elemento no encontrado.\n");

    return 0;
}

void printPersona(void* pv)
{
    tPersona* pp=(tPersona*)pv;
    printf("%d: %s, %s. Peso: %.2f\n",pp->dni,pp->apellido,pp->nombres,pp->peso);
}

int cmpdni(const void* a,const void* b)
{
    tPersona* pa=(tPersona*)a;
    tPersona* pb=(tPersona*)b;

    return (pa->dni)-(pb->dni);
}

void* map(void* vec, unsigned ce, unsigned size, void accion(void*))
{
    unsigned i;
    void* pini=vec;

    for (i=0;i<ce;i++)
    {
        accion(vec);
        vec=(char*)vec+size;
    }

    return pini;
}
