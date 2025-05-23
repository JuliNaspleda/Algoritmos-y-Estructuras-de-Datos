#include <stdio.h>
#include <stdlib.h>
#include "../../../../../../Libraries/estatica/cola.h"
//#include "../../../../../../Libraries/dinamica/cola.h"

typedef struct
{
    unsigned numerocuenta;
    unsigned movimiento;
    unsigned numeroelem;
}tRegistro;

int main()
{
    FILE* pf;
    FILE* pfmayores;
    FILE* pfmenores;
    FILE* pferror;
    tRegistro r_registro,w_registro;
    tCola cola;
    unsigned numcuenta,movacum=0;

    crear_cola(&cola);
    pf=fopen("movimientos.dat","rb");
    if(!pf)
        puts("Error al abrir el archivo.");
    else
    {
        pfmayores=fopen("mayores.csv","wt");
        if(!pfmayores)
        {
            fclose(pf);
            puts("Error al abrir el archivo.");
        }
        else
        {
            pfmenores=fopen("menores.csv","wt");
            if(!pfmenores)
            {
                fclose(pf);
                fclose(pfmayores);
                puts("Error al abrir el archivo.");
            }
            else
            {
                pferror=fopen("errores.csv","wt");
                if(!pferror)
                {
                    fclose(pf);
                    fclose(pfmayores);
                    fclose(pfmenores);
                    puts("Error al abrir el archivo.");
                }
                else
                {
                    fread(&r_registro,sizeof(r_registro),1,pf);
                    while(!feof(pf))
                    {
                        movacum=0;
                        numcuenta=r_registro.numerocuenta;
                        while(!feof(pf) && r_registro.numerocuenta==numcuenta)
                        {
                            movacum+=r_registro.movimiento;
                            if(!poner_en_cola(&cola,&r_registro,sizeof(r_registro)))
                            {
                                fprintf(pferror,"%u;%u\n",numcuenta,movacum);
                                while(!feof(pf) && r_registro.numerocuenta==numcuenta)
                                    fread(&r_registro,sizeof(r_registro),1,pf);
                                vaciar_cola(&cola);
                            }
                            fread(&r_registro,sizeof(r_registro),1,pf);
                        }
                        while(!cola_vacia(&cola))
                        {
                            sacar_de_cola(&cola,&w_registro,sizeof(w_registro));
                            if(movacum>=10000)
                                fprintf(pfmayores,"%u;%u;%u\n",w_registro.numerocuenta,w_registro.movimiento,w_registro.numeroelem);
                            else
                                fprintf(pfmenores,"%u;%u;%u\n",w_registro.numerocuenta,w_registro.movimiento,w_registro.numeroelem);
                        }
                    }
                }
            }
            fclose(pf);
            fclose(pfmayores);
            fclose(pfmenores);
            fclose(pferror);
        }
    }

    return 0;
}
