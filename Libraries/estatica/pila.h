#ifndef PILA_H_INCLUDED
#define PILA_H_INCLUDED

#include <stdlib.h>
#include <string.h>
//#define TAM_PILA 57 //en bytes
#define TAM_PILA 256 //en bytes
#define PILA_LLENA 0
#define OK 1
#define PILA_VACIA 0

typedef struct
{
    char vec[TAM_PILA];
    unsigned tope;
}t_pila;

void crear_pila(t_pila* pp);//pp: puntero a pila
int poner_en_pila(t_pila* pp, const void* dato, size_t tam);//push
int sacar_de_pila(t_pila* pp, void* dato, size_t tam);//pop
int ver_tope_pila(t_pila* pp, void* dato, size_t tam);
int pila_vacia(const t_pila* pp);
int pila_llena(const t_pila* pp, size_t tam);
void vaciar_pila(t_pila* pp);

#endif // PILA_H_INCLUDED
