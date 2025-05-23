#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "lib.h"
#include "funciones_para_genericos.h"

void trozar_empleado(char* line, tEmpleado* empleado);
int descargar_empleados(char* filepath, tEmpleado* empleados);


int main()
{
    tEmpleado* empleados;
    tEmpleado emp;
    tPila pila;
    tCola cola;
    tLista lista;
    tArbol arbol;
    size_t tamprueba;
    int i;
    ///BAJO A MEMORIA LOS 100 EMPLEADOS DE empleados.csv (para practicar)
    empleados = malloc(100*sizeof(tEmpleado));
    if(!empleados)
        return 1;
    if(!descargar_empleados("empleados.csv",empleados))
        return 2;
//    for(i=0;i<100;i++)
//        printEmpleado(&empleados[i],NULL);
    ///PRUEBA PILA
    printf("PRUEBA PILA\n\n");
    crear_pila(&pila);

    for(i=0;i<100;i++)
        poner_en_pila(&pila,&empleados[i],sizeof(tEmpleado));


//    if(ver_tope_pila(&pila,&emp,sizeof(tEmpleado)))
//        printEmpleado(&emp,NULL);
//    vaciar_pila(&pila);

    while(sacar_de_pila(&pila,&emp,sizeof(tEmpleado)))
        printEmpleado(&emp,NULL);
    if(pila_vacia(&pila))
        puts("Pila vacia");

    tamprueba = 60000;
    if(pila_llena(&pila,tamprueba))
        printf("No se puede insertar un elemento de %d bytes\n",(int)tamprueba);
    else
        printf("Es posible insertar un elemento de %d bytes\n",(int)tamprueba);

    ///PRUEBA COLA
    printf("\n\n\n\nPRUEBA COLA\n\n");
    crear_cola(&cola);

    for(i=0;i<100;i++)
        poner_en_cola(&cola,&empleados[i],sizeof(tEmpleado));


//    if(ver_frente_cola(&cola,&emp,sizeof(tEmpleado)))
//        printEmpleado(&emp,NULL);
//    vaciar_cola(&cola);

    while(sacar_de_cola(&cola,&emp,sizeof(tEmpleado)))
        printEmpleado(&emp,NULL);
    if(cola_vacia(&cola))
        puts("Cola vacia");

    tamprueba = 60000;
    if(cola_llena(&cola,tamprueba))
        printf("No se puede insertar un elemento de %d bytes\n",(int)tamprueba);
    else
        printf("Es posible insertar un elemento de %d bytes\n",(int)tamprueba);

    ///PRUEBA LISTA SIMPLE
    printf("\n\n\n\nLISTA SIMPLE\n\n");
    crear_lista(&lista);

    for(i=0;i<100;i++)
        insertar_primero_lista(&lista,&empleados[i],sizeof(tEmpleado));

    map(&lista,printEmpleado,NULL);

    printf("\n\nAHORA LA ORDENO\n");
    ordenar_seleccion_lista(&lista,cmpdni);
    map(&lista,printEmpleado,NULL);

    vaciar_lista(&lista);
    if(lista_vacia(&lista))
        puts("Lista vacia");

    printf("\n\nAHORA INSERTO ORDENADAMENTE\n");
    for(i=0;i<100;i++)
        insertar_ordenado_lista(&lista,&empleados[i],sizeof(tEmpleado),cmpdni);
    map(&lista,printEmpleado,NULL);

    vaciar_lista(&lista);
    if(lista_vacia(&lista))
        puts("Lista vacia");

    ///PRUEBA ARBOL BINARIO DE BÚSQUEDA
    printf("\n\n\n\nARBOL BINARIO DE BUSQUEDA\n\n");
    crear_arbol(&arbol);

    for(i=0;i<100;i++)
        poner_en_arbol(&arbol,&empleados[i],sizeof(tEmpleado),cmpdni);
    recorrer_en_orden(&arbol,NULL,printEmpleado_arbol);

    emp.dni = 10786710;
    printf("\n\nSaco del arbol el empleado con dni %d\n\n",emp.dni);
    sacar_de_arbol(&arbol,&emp,sizeof(tEmpleado),cmpdni);

    recorrer_en_orden(&arbol,NULL,printEmpleado_arbol);

    vaciar_arbol(&arbol);

    if(arbol_vacio(&arbol))
        puts("Arbol vacio");

    free(empleados);
    return 0;
}

void trozar_empleado(char* line, tEmpleado* empleado)
{
    char* pipe;

    pipe = strrchr(line,'|');
    sscanf(pipe + 1,"%f",&empleado->sueldo);
    *pipe = '\0';

    pipe = strrchr(line,'|');
    strcpy(empleado->nombre,pipe + 1);
    *pipe = '\0';

    sscanf(line,"%u",&empleado->dni);
}

int descargar_empleados(char* filepath, tEmpleado* empleados)
{
    char line[100];
    FILE* pf = fopen(filepath,"rt");
    if(!pf)
        return 0;

    while(fgets(line,sizeof(line),pf))
    {
        trozar_empleado(line,empleados);
        empleados++;
    }

    fclose(pf);
    return 1;
}
