#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../../../../../../Libraries/estatica/pila.h"
//#include "../../../../../../Libraries/dinamica/pila.h"



int parentesis_ok(char* cad);

int main()
{
    int i;
    char cadenas[][7]={"{[]()}",
                       "{[()]}",
                       "[{(])}",
                       "(((",
                       "]]]"};
    for (i=0;i<sizeof(cadenas)/7;i++)
    {
        if(parentesis_ok(cadenas[i]))
            printf("Cadena %s esta ok.\n",cadenas[i]);
        else
            printf("Cadena %s NO esta ok.\n",cadenas[i]);
    }


    return 0;
}

int parentesis_ok(char* cad)
{
    t_pila pila;
    unsigned pos;
    char aux;
    char mat[2][4]={{'(','[','{','\0'},
                    {')',']','}','\0'}};

    crear_pila(&pila);
    while (*cad)
    {
        if(*cad=='(' || *cad=='[' || *cad=='{')
        {
            pos=strchr(mat[0],*cad) - mat[0];
            poner_en_pila(&pila,&mat[1][pos],sizeof(char));
        }
        else if(*cad==')' || *cad==']' || *cad=='}')
        {
            if(!sacar_de_pila(&pila,&aux,sizeof(char)))
                return 0;
            if(aux != *cad)
                return 0;
        }
        else
            return 0;

        cad++;
    }
    if(pila_vacia(&pila))
        return 1;

    return 0;
}
