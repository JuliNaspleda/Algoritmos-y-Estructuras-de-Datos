#ifndef FUNCIONES_PARA_GENERICOS_H_INCLUDED
#define FUNCIONES_PARA_GENERICOS_H_INCLUDED

typedef struct
{
    char nombre[40];
    int dni;
    char estado;
}tAlumno;

typedef struct
{
    int pos;
    int dni;
}tRegistroIndice;

void printAlumno(void* a, void* params);
void printIndice(void* a, void* params);
int cmpDni(const void* a,const void* b);
void accion_grabar_indice(void* registro, void* pf);

#endif // FUNCIONES_PARA_GENERICOS_H_INCLUDED
