#ifndef FUNCIONES_PARA_GENERICOS_H_INCLUDED
#define FUNCIONES_PARA_GENERICOS_H_INCLUDED

#include <stdlib.h>

#define TAM_NOMBRE 41

typedef struct
{
    unsigned dni;
    char nombre[TAM_NOMBRE];
    float sueldo;
}tEmpleado;

int cmpdni(const void* a, const void* b);
void printEmpleado(void* info, void* param);
void printEmpleado_arbol(void* info, void* param, size_t tam, unsigned n);

#endif // FUNCIONES_PARA_GENERICOS_H_INCLUDED
