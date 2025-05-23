#include <stdio.h>
#include <stdlib.h>

char* rstrrchr (char* cad, char bus);

int main()
{
    char palabra[]="eaiooae";
    char* ret;

    ret=rstrrchr(palabra,'a');
    if(ret)
        printf("%c, %lli",*ret,ret-palabra);
    else
        printf("NULL\n");

    return 0;
}

char* rstrrchr (char* cad, char bus)
{
    char* ret;
    if(*cad)
        ret=rstrrchr(cad+1,bus);
    else
        return NULL;

    if(ret==NULL && *cad==bus)
        return cad;
    return ret;
}
