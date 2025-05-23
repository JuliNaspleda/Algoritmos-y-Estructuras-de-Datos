#include <stdio.h>
#include <stdlib.h>
#include "../../../../../../Libraries/dinamica/pila_circular.h"
#define TAM_PALABRA 30

int main()
{
    tPila pila;
    int i;
    int numeros[]={1,2,3,4,5,6,7,8,9,10};
    int num;
    char cadenas[][TAM_PALABRA]={"Julian",
                                 "Naspleda",
                                 "Texto a eliminar"};
    char palabra[TAM_PALABRA];

    //printf("%d",strlen(cadenas[0])+1);
    crear_pila(&pila);
    for (i=0;i<(int)sizeof(cadenas)/TAM_PALABRA;i++)
    {
        if(!poner_en_pila(&pila,cadenas[i],strlen(cadenas[i])+1))
            puts("No se pudo poner el elemento en la pila.");
        else
        {
            ver_tope_pila(&pila,palabra,TAM_PALABRA);
            puts(palabra);
        }

    }
    if(pila_llena(&pila,1))
        printf("\nLa pila se encuentra llena.\n");
    else
        printf("\nLa pila NO se encuentra llena.\n");
    printf("\nAhora saco el elemento del tope de la pila:\n");
    sacar_de_pila(&pila,palabra,TAM_PALABRA);
    printf("%s\n",palabra);
    ver_tope_pila(&pila,palabra,TAM_PALABRA);
    printf("\nPor lo que ahora el tope de la pila contiene:\n%s\n",palabra);
    printf("\nFinalmente vacio la pila:\n");
    vaciar_pila(&pila);
    if(pila_vacia(&pila))
        printf("Pila vacia.\n");
    else
        printf("Fallo al vaciar la pila.\n");

     printf("\n\nAhora muestro con un vector de numeros, los ingreso:\n");
    for (i=0;i<(int)sizeof(numeros)/(int)sizeof(int);i++)
    {
        if(!poner_en_pila(&pila,&numeros[i],sizeof(int)))
            printf("\nNo se pudo poner el elemento en la pila.");
        else
            printf("%-4d",numeros[i]);
    }
    printf("\n\nAl sacarlos, es LIFO a diferencia de la cola que era FIFO:\n");
    while(sacar_de_pila(&pila,&num,sizeof(int)))
        printf("%-4d",num);

    return 0;
}
