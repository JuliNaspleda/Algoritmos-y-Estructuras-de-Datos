#include <stdio.h>
#include <stdlib.h>
//#include "../../../../../../Libraries/dinamica/pila.h"
#include "../../../../../../Libraries/estatica/pila.h"

#define TAM_NUM 200

int cargar_num_en_pila (char* filename, t_pila* pp);
void sumarnumeros (t_pila* num1, t_pila* num2, t_pila* res);
int cargar_res_en_arch(char* filename,t_pila* res);

int main()
{
    t_pila pila1,pila2,pila_res;

    crear_pila(&pila1);
    crear_pila(&pila2);
    crear_pila(&pila_res);
    cargar_num_en_pila("num1.txt",&pila1);
    cargar_num_en_pila("num2.txt",&pila2);
    sumarnumeros(&pila1,&pila2,&pila_res);
    cargar_res_en_arch("res.txt",&pila_res);

    return 0;
}

int cargar_num_en_pila (char* filename, t_pila* pp)
{
    FILE* pf;
    char num[TAM_NUM];
    char* pnum;
    int digito;

    pf=fopen(filename, "rt");
    if(!pf)
        return 0;

    pnum=num;
    fgets(num,sizeof(num),pf);
    fclose(pf);
    while ((*pnum) && (*pnum)!='\n')
    {
        digito=(*pnum)-'0';
        if(!poner_en_pila(pp,&digito,sizeof(int)))
            return 0;
        pnum++;
    }
    return 1;
}

void sumarnumeros (t_pila* num1, t_pila* num2, t_pila* res)
{
    int dignum1,dignum2,digres,carry=0;

    while(!pila_vacia(num1) || !pila_vacia(num2))//mientras alguna de las dos pilas tenga digitos
    {
        if(!sacar_de_pila(num1,&dignum1,sizeof(int)))
        {
            sacar_de_pila(num2,&dignum2,sizeof(int));
            digres=(dignum2+carry)%10;
            carry=(dignum2+carry)/10;
        }
        else if(!sacar_de_pila(num2,&dignum2,sizeof(int)))
        {
            digres=(dignum1+carry)%10;
            carry=(dignum1+carry)/10;
        }
        else
        {
            digres=(dignum1+dignum2+carry)%10;
            carry=(dignum1+dignum2+carry)/10;
        }
        poner_en_pila(res,&digres,sizeof(int));
    }
    if(carry)
        poner_en_pila(res,&carry,sizeof(int));
}

int cargar_res_en_arch(char* filename,t_pila* res)
{
    FILE* pf;
    int digito;

    pf=fopen(filename,"wt");
    if(!pf)
        return 0;
    while(sacar_de_pila(res,&digito,sizeof(int)))
    {
        fprintf(pf,"%d",digito);
        fprintf(stdout,"%d",digito);//linea solo para no tener que abrir el txt para ver el resultado
    }
    fclose(pf);

    return 1;
}
