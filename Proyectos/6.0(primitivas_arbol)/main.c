#include <stdio.h>
#include <stdlib.h>
#include "../../../../../../Libraries/dinamica/arbol.h"
#include "../../../../../../Libraries/funciones_para_genericos.h"

int crear_archivo(void* vec, size_t tamelem, unsigned ce, char* filename);

int main()
{
    //int numeros[] = {50,25,15,35,75,65,85};
    int numeros[] = {100,50,25,75,150,125,175,160,165,190};
    int numeros_ord[] = {25,50,75,100,125,150,160,165,175,190};
    int i, elim, bus;
    tArbol arbol;

    crear_arbol(&arbol);

    for (i=0;i<(int)(sizeof(numeros)/sizeof(int));i++)
        poner_en_arbol(&arbol,&numeros[i],sizeof(int),cmpint);
        //poner_en_arbol_iterativo(&arbol,&numeros[i],sizeof(int),cmpint);

    //al recorrer en preorden me deberia dar:
    //50,25,15,35,75,65,85
    printf("Preorden: ");
    recorrer_preorden_simple(&arbol,printInt,NULL);
    printf("\n\n");

    //al recorrer en inorden me deberia dar:
    //15,25,35,50,65,75,85
    printf("Inorden: ");
    recorrer_inorden_simple(&arbol,printInt,NULL);
    printf("\n\n");

    //al recorrer en posorden me deberia dar:
    //15,35,25,65,85,75,50
    printf("Posorden: ");
    recorrer_posorden_simple(&arbol,printInt,NULL);
    printf("\n\n");

    printf("Altura del arbol: %d\n",altura_arbol(&arbol));
    printf("Cantidad de nodos del arbol: %d\n",cant_nodos_arbol(&arbol));

    printf("\n\n");

    bus = 165;
    printf("Elemento buscado: %d\n",bus);
    if(buscar_en_arbol(&arbol,&bus,sizeof(int),cmpint))
        printf("Elemento encontrado: %d\n",bus);
    else
        printf("%d no encontrado\n",bus);

    printf("\n\n");

    elim = 150;
    if(sacar_de_arbol(&arbol,&elim,sizeof(int),cmpint))
        printf("Elemento eliminado: %d\n",elim);
    printf("Inorden: ");
    recorrer_inorden_simple(&arbol,printInt,NULL);

    vaciar_arbol(&arbol);
    if(!arbol)
        printf("\nArbol vacio.\n");

    crear_arbol(&arbol);

    printf("\n\nCARGANDO DESDE UN VECTOR ORDENADO:\n");

    cargar_desde_vec_ordenado(&arbol,numeros_ord,sizeof(numeros_ord)/sizeof(int),sizeof(int));

    printf("Preorden: ");
    recorrer_preorden_simple(&arbol,printInt,NULL);
    printf("\n\n");

    printf("Inorden: ");
    recorrer_inorden_simple(&arbol,printInt,NULL);
    printf("\n\n");

    printf("Posorden: ");
    recorrer_posorden_simple(&arbol,printInt,NULL);
    printf("\n\n");

    printf("Altura del arbol: %d\n",altura_arbol(&arbol));
    printf("Cantidad de nodos del arbol: %d\n",cant_nodos_arbol(&arbol));

    printf("\n\n");

    vaciar_arbol(&arbol);
    if(!arbol)
        printf("\nArbol vacio.\n");

    printf("\n\nCARGANDO DESDE UN ARCHIVO BINARIO ORDENADO:\n");

    crear_archivo(numeros_ord,sizeof(int),sizeof(numeros_ord)/sizeof(int),"numeros_ordenados.dat");

    crear_arbol(&arbol);

    cargar_desde_archivo_ordenado(&arbol,"numeros_ordenados.dat",sizeof(int));

    printf("Preorden: ");
    recorrer_preorden_simple(&arbol,printInt,NULL);
    printf("\n\n");

    printf("Inorden: ");
    recorrer_inorden_simple(&arbol,printInt,NULL);
    printf("\n\n");

    printf("Posorden: ");
    recorrer_posorden_simple(&arbol,printInt,NULL);
    printf("\n\n");

    printf("Altura del arbol: %d\n",altura_arbol(&arbol));
    printf("Cantidad de nodos del arbol: %d\n",cant_nodos_arbol(&arbol));

    if(es_balanceado(&arbol))
        printf("\nEl arbol es balanceado");
    else
        printf("\nEl arbol NO es balanceado");

    if(es_completo(&arbol))
        printf("\nEl arbol es completo");
    else
        printf("\nEl arbol NO es completo");


    printf("\n\n");

    vaciar_arbol(&arbol);
    if(!arbol)
        printf("\nArbol vacio.\n");

    return 0;
}

int crear_archivo(void* vec, size_t tamelem, unsigned ce, char* filename)
{
    FILE* pf;

    pf = fopen(filename,"wb");
    if(!pf)
        return 0;
    fwrite(vec,tamelem,ce,pf);
    fclose(pf);
    return 1;
}
