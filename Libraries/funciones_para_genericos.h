#ifndef FUNCIONES_PARA_GENERICOS_H_INCLUDED
#define FUNCIONES_PARA_GENERICOS_H_INCLUDED

#include <stdio.h>

int cmpint(const void* a, const void* b);
void printInt(void* elem, void* param);
int divisible_por(const void* elem, void* num);
void acumular_enteros(const void* elem, void* reduc, void* param);
int leer_desde_vec(void* info, void* vec, unsigned pos, size_t tam);
int leer_desde_archivo(void* info, void* pf, unsigned pos, size_t tam);

#endif // FUNCIONES_PARA_GENERICOS_H_INCLUDED
