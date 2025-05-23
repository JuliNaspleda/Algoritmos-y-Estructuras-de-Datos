#include <stdio.h>
#include <stdlib.h>
#include "../../../../../../Libraries/dinamica/lista_dob.h"
#include "../../../../../../Libraries/funciones_para_genericos.h"

int main()
{
    int numeros[20]={20,6,15,17,2,9,1,8,12,10};
    int ordenados[20]={17,15,13,11,9,7,5,3,1,0};
    int i,num_nue,num_elim,num;
    tLista lista;

    crear_lista(&lista);
    for (i=0;i<10;i++)
        poner_primero_lista(&lista,&numeros[i],sizeof(int));
    printf("Lista inicial:\n");
    map(&lista,printInt,NULL);

    num_elim = 17;
    printf("\n\nLista luego de eliminar el %d:\n",num_elim);
    sacar_elem_lista(&lista,&num_elim,sizeof(int),cmpint);
    map(&lista,printInt,NULL);

    sacar_primero_lista(&lista,&num_elim,sizeof(int));
    printf("\n\nLista luego de eliminar el primero (%d):\n",num_elim);
    map(&lista,printInt,NULL);

    sacar_ultimo_lista(&lista,&num_elim,sizeof(int));
    printf("\n\nLista luego de eliminar el ultimo (%d):\n",num_elim);
    map(&lista,printInt,NULL);

    num_nue = 11;
    printf("\n\nLista luego de poner el ultimo (%d):\n",num_nue);
    poner_ultimo_lista(&lista,&num_nue,sizeof(int));
    map(&lista,printInt,NULL);

    num_nue = -6;
    printf("\n\nLista luego de poner el %d en la posicion 2:\n",num_nue);
    poner_pos_lista(&lista,&num_nue,sizeof(int),2);//en la posición 2
    map(&lista,printInt,NULL);

    num_nue = 4;
    if(poner_pos_lista(&lista,&num_nue,sizeof(int),18))//en la posición 18
    {
        printf("\n\nLista luego de poner el %d en la posicion 18:\n",num_nue);
        map(&lista,printInt,NULL);
    }
    else
        printf("\n\nSe intento poner el %d en la posicion 18, pero esa posicion es invalida.",num_nue);

    vaciar_lista(&lista);

    for (i=0;i<10;i++)
        poner_primero_lista(&lista,&ordenados[i],sizeof(int));
    printf("\n\nLista inicial:\n");
    map(&lista,printInt,NULL);

    num_nue = 10;
    poner_orden_lista(&lista,&num_nue,sizeof(int),cmpint);
    printf("\n\nLista luego de poner el %d odenadamente:\n",num_nue);
    map(&lista,printInt,NULL);

    num_nue = 10;
    if(poner_orden_lista(&lista,&num_nue,sizeof(int),cmpint))
    {
        printf("\n\nLista luego de poner el %d odenadamente:\n",num_nue);
        map(&lista,printInt,NULL);
    }
    else
        printf("\n\nSe intento poner el %d pero ese numero ya existia. No ingreso duplicados.",num_nue);

    num_elim = 100;
    if(sacar_elem_lista(&lista,&num_elim,sizeof(int),cmpint))
    {
        printf("\n\nLista luego de eliminar el %d:\n",num_elim);
        map(&lista,printInt,NULL);
    }
    else
        printf("\n\nSe intento eliminar el %d, pero ese numero no existia en la lista.",num_elim);

    num_elim = 0;
    if(sacar_elem_ord_lista(&lista,&num_elim,sizeof(int),cmpint))
    {
        printf("\n\nLista luego de eliminar el %d:\n",num_elim);
        map(&lista,printInt,NULL);
    }
    else
        printf("\n\nSe intento eliminar el %d de manera ordenada, pero ese numero no existia en la lista.",num_elim);

    printf("\n\nLista actual:\n");
    map(&lista,printInt,NULL);
    printf("\n\nVacio la lista:\n");
    vaciar_lista(&lista);
    if(lista_vacia(&lista))
        printf("\n\nLa lista esta vacia.\n");
    else
        map(&lista,printInt,NULL);

    for (i=0;i<10;i++)
        poner_primero_lista(&lista,&numeros[i],sizeof(int));
    printf("\n\nLista recorrida de principio a fin:\n");
    ver_primero_lista(&lista,&num,sizeof(int));
    printf("%-4d",num);
    while(ver_siguiente_lista(&lista,&num,sizeof(int)))
        printf("%-4d",num);
    ver_primero_lista(&lista,&num,sizeof(int));//solo para mover el puntero a lista y chequear que funcione ver ultimo

    printf("\n\nLista recorrida de fin a principio:\n");
    ver_ultimo_lista(&lista,&num,sizeof(int));
    printf("%-4d",num);
    while(ver_anterior_lista(&lista,&num,sizeof(int)))
        printf("%-4d",num);

    printf("\n\nVacio la lista:\n");
    vaciar_lista(&lista);
    if(lista_vacia(&lista))
        printf("\n\nLa lista esta vacia.\n");
    else
        map(&lista,printInt,NULL);

    return 0;
}
