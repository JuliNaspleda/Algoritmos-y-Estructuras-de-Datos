#include "menu.h"

char menu(const char* mensaje, const char* opciones)
{
    char opc;
    int c,primeravez=1;

    do
    {
        printf("%s%s",(primeravez? primeravez=0,"" : "Error: opcion invalida.\n"),mensaje);
        scanf("%c",&opc);
        while ((c = getchar()) != '\n' && c != EOF);

    }while (!strchr(opciones,opc));

    return opc;
}
