#include <stdio.h>
#include <stdlib.h>
#include "../../../../../../Libraries/menu.h"

int main()
{
    char opcion;

    do
    {
        system("cls");
        opcion=menu("Ingrese una opcion:\n"
                    "Opcion A-->A\n"
                    "Opcion B-->B\n"
                    "Salir-->F\n","ABFabf");
        system("cls");

        switch (opcion)
        {
        case 'A':
        case 'a':
            puts("Esta es la opcion A.\n");
            system("pause");
            break;
        case 'B':
        case 'b':
            puts("Esta es la opcion B.\n");
            system("pause");
            break;
        case 'F':
        case 'f':
            puts("Fin del programa.\n");
            system("pause");
            break;
        }

    }while(opcion != 'F' && opcion != 'f');

    return 0;
}
