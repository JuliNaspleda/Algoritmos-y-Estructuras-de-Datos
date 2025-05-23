#ifndef RECURSIVIDAD_H_INCLUDED
#define RECURSIVIDAD_H_INCLUDED
#include <stdlib.h>

typedef struct
{
    int dni;
    char apellido[20];
    char nombres[30];
    float peso;
}tPersona;

int potencia(int base, int exponente);//para exponentes no negativos
int producto(int num_a, int num_b);
void dec_a_bin(int num);
int ackermann(int m, int n);
int rstrlen(char* cad);
int respalindromo(char* cad);
void* bsearch(const void* key,const void* vec, size_t ce, size_t tam, int cmp(const void*,const void*));
void* rbsearch(const void* key,const void* vec, size_t ce, size_t tam, int cmp(const void*,const void*));

#endif // RECURSIVIDAD_H_INCLUDED
