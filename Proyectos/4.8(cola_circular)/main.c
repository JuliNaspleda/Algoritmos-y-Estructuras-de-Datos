#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../../../../../../Libraries/dinamica/cola_circular.h"

#define TAM_PALABRA 20

int main()
{
    tCola cola;
    int i;
    int numeros[]={1,2,3,4,5,6,7,8,9,10};
    int num;
    char cadenas[][TAM_PALABRA]={"Julian",
                                 "Naspleda",
                                 "Texto a eliminar"};
    char palabra[TAM_PALABRA];

    //printf("%d",strlen(cadenas[0])+1);
    crear_cola(&cola);
    for (i=0;i<(int)(sizeof(cadenas)/TAM_PALABRA);i++)
    {
        if(!poner_en_cola(&cola,cadenas[i],strlen(cadenas[i])+1))
            puts("No se pudo poner el elemento en la cola.");
        else
            puts(cadenas[i]);
    }
    if(cola_llena(&cola,1))
        printf("\nLa cola se encuentra llena.\n");
    else
        printf("\nLa cola NO se encuentra llena.\n");
    printf("\nAhora saco el primer elemento de la cola:\n");
    sacar_de_cola(&cola,palabra,TAM_PALABRA);
    printf("%s\n",palabra);
    ver_frente_cola(&cola,palabra,TAM_PALABRA);
    printf("\nPor lo que ahora el frente de la cola contiene:\n%s\n",palabra);
    printf("\nFinalmente vacio la cola:\n");
    vaciar_cola(&cola);
    if(cola_vacia(&cola))
        printf("Cola vacia.\n");
    else
        printf("Fallo al vaciar la cola.\n");

    printf("\n\nAhora muestro con un vector de numeros, los ingreso:\n");
    for (i=0;i<(int)(sizeof(numeros)/sizeof(int));i++)
    {
        if(!poner_en_cola(&cola,&numeros[i],sizeof(int)))
            printf("\nNo se pudo poner el elemento en la cola.");
        else
            printf("%-4d",numeros[i]);
    }
    printf("\n\nAl sacarlos, es FIFO a diferencia de la pila que era LIFO:\n");
    while(sacar_de_cola(&cola,&num,sizeof(int)))
        printf("%-4d",num);

    return 0;
}
