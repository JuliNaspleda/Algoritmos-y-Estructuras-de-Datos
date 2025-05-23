#include <stdio.h>
#include <stdlib.h>
#include "../../../../../../Libraries/dinamica/lista.h"
#include "../../../../../../Libraries/funciones_para_genericos.h"

int main()
{
    int numeros[20]={20,6,15,17,2,9,1,8,12,10};
    int duplicados[20]={1,2,2,3,1,4,5,6,11,4,1,2,7,3,12,10,1,2,10};
    int top10[20]={5,8,11,2,20,5,17,3,12,7,21,4,1,16,0,15};
    int podio[20]={1,2,2,1,1,3,4,5,5};
    int i,num_nue,num_elim,param,acum;
    tLista lista;

    crear_lista(&lista);
    for (i=0;i<10;i++)
        poner_primero_lista(&lista,&numeros[i],sizeof(int));
    printf("Lista inicial:\n");
    map(&lista,printInt,NULL);

    num_elim = 17;
    sacar_elem_lista(&lista,&num_elim,sizeof(int),cmpint);
    printf("\n\nLista luego de eliminar el %d:\n",num_elim);
    map(&lista,printInt,NULL);

    sacar_primero_lista(&lista,&num_elim,sizeof(int));
    printf("\n\nLista luego de eliminar el primero (%d):\n",num_elim);
    map(&lista,printInt,NULL);

    sacar_ultimo_lista(&lista,&num_elim,sizeof(int));
    printf("\n\nLista luego de eliminar el ultimo (%d):\n",num_elim);
    map(&lista,printInt,NULL);

    num_nue = 11;
    poner_ultimo_lista(&lista,&num_nue,sizeof(int));
    printf("\n\nLista luego de poner el ultimo (%d):\n",num_nue);
    map(&lista,printInt,NULL);

    num_nue = -6;
    poner_pos_lista(&lista,&num_nue,sizeof(int),2);//en la posición 2
    printf("\n\nLista luego de poner el %d en la posicion 2:\n",num_nue);
    map(&lista,printInt,NULL);

    num_nue = 4;
    if(poner_pos_lista(&lista,&num_nue,sizeof(int),18))//en la posición 18
    {
        printf("\n\nLista luego de poner el %d en la posicion 18:\n",num_nue);
        map(&lista,printInt,NULL);
    }
    else
        printf("\n\nSe intento poner el %d en la posicion 18, pero esa posicion es invalida.",num_nue);

    ordenar_sel_lista(&lista,cmpint);
    printf("\n\nLista ordenada:\n");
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

    param = 2;
    filter(&lista,divisible_por,&param);
    printf("\n\nLista luego de filtrar por pares:\n");
    map(&lista,printInt,NULL);

    acum = 0;
    reduce(&lista,&acum,acumular_enteros,NULL);
    printf("\n\nLa suma de todos los elementos restantes es %d.\n",acum);

    printf("\n\nVacio la lista.\n");
    vaciar_lista(&lista);

    if(lista_vacia(&lista))
        printf("\n\nLa lista esta vacia.\n");
    else
        map(&lista,printInt,NULL);

    for (i=0;i<19;i++)
        poner_primero_lista(&lista,&duplicados[i],sizeof(int));
    printf("\nNueva lista inicial:\n");
    map(&lista,printInt,NULL);

    //eliminar_no_duplicados(&lista,cmpint);
    eliminar_duplicados(&lista,cmpint);
    //eliminar_todos_duplicados(&lista,cmpint);
    printf("\n\nLista luego de eliminar duplicados:\n");
    map(&lista,printInt,NULL);

    eliminar_duplicados(&lista,cmpint);
    printf("\n\nSi trato de eliminar duplicados devuelta no cambia nada:\n");
    map(&lista,printInt,NULL);

    vaciar_lista(&lista);
    printf("\n\n");

    for (i=0;i<16;i++)
    {
        if(insertar_top_n(&lista,&top10[i],sizeof(int),cmpint,10))
            printf("\n\n%d ingresado.\n",top10[i]);
        else
            printf("\n\n%d no ingreso a la lista.\n",top10[i]);
        printf("Lista top %d:\n",10);
        map(&lista,printInt,NULL);
    }
    printf("\n\n\nNueva lista top %d:\n",10);
    map(&lista,printInt,NULL);
    vaciar_lista(&lista);

    for (i=0;i<9;i++)
    {
        if(insertar_en_podio(&lista,&podio[i],sizeof(int),cmpint))
            printf("\n\n%d ingresado.\n",podio[i]);
        else
            printf("\n\n%d no ingreso a la lista.\n",podio[i]);
        printf("Lista podio:\n");
        map(&lista,printInt,NULL);
    }
    printf("\n\n\nPodio final:\n");
    map(&lista,printInt,NULL);
    vaciar_lista(&lista);

    for (i=0;i<10;i++)
        poner_primero_lista(&lista,&numeros[i],sizeof(int));
    printf("\n\nLista inicial al reves:\n");
    rmap(&lista,printInt,NULL);
    vaciar_lista(&lista);

    return 0;
}
