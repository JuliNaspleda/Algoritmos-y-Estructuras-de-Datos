#include <stdio.h>
#include <stdlib.h>
#include "../../../../../../Libraries/recursividad.h"

int main()
{
    char cad[]="!Arriba la BIRRA!!!";
    if(respalindromo(cad))
        printf("%s es palindromo",cad);
    return 0;
}
