#include <stdio.h>
#include <stdlib.h>
#include "../../../../../../Libraries/dinamica/pila.h"

int main()
{
    int numeros[] = {10,12,5,2,8,9,7,1,15,0};
    int num,i;
    t_pila pila, pilaAux;

    crear_pila(&pila);
    crear_pila(&pilaAux);

    for (i=0;i<(int)(sizeof(numeros)/sizeof(int));i++)
    {
        while((ver_tope_pila(&pila,&num,sizeof(int))) && (num > numeros[i]))
        {
            sacar_de_pila(&pila,&num,sizeof(int));
            poner_en_pila(&pilaAux,&num,sizeof(int));
            ver_tope_pila(&pila,&num,sizeof(int));
        }
        poner_en_pila(&pila,&numeros[i],sizeof(int));
        while(sacar_de_pila(&pilaAux,&num,sizeof(int)))
            poner_en_pila(&pila,&num,sizeof(int));
    }

    while(sacar_de_pila(&pila,&num,sizeof(int)))
        printf("%d\t",num);

    vaciar_pila(&pila);
    vaciar_pila(&pilaAux);

    return 0;
}
