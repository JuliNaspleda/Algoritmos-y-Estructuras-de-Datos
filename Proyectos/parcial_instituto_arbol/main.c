#include <stdio.h>
#include <stdlib.h>
#include "lib.h"
#include "funciones_para_genericos.h"

int main()
{
//    tAlumno alumno;
//    tRegistroIndice registro;
//    FILE* pind;
//    FILE* pf = fopen("alumnos.dat","rb");
//    if(!pf)
//        return 1;
//    fread(&alumno,sizeof(tAlumno),1,pf);
//    while(!feof(pf))
//    {
//        printAlumno(&alumno,NULL);
//        fread(&alumno,sizeof(tAlumno),1,pf);
//    }
//    printf("\n\nINDICE:\n");
//    pind = fopen("alumnos.idx","rb");
//    if(!pind)
//        return 1;
//    fread(&registro,sizeof(tRegistroIndice),1,pind);
//    while(!feof(pind))
//    {
//        printIndice(&registro,NULL);
//        fread(&registro,sizeof(tRegistroIndice),1,pind);
//    }
//    fclose(pf);
//    fclose(pind);

    FILE* pf;
    FILE* pindice;
    tAlumno alumno;
    tArbol idxArbol;
    tRegistroIndice registro;

    crear_arbol(&idxArbol);

    insertar_desde_archivo_ordenado(&idxArbol,"alumnos.idx",sizeof(tRegistroIndice));
    recorrer_en_orden(&idxArbol,printIndice,NULL);

    registro.dni = 43456789;
    sacar_de_arbol(&idxArbol,&registro,sizeof(tRegistroIndice),cmpDni);
    printf("\n\nREGISTRO ELIMINADO:\n");
    printIndice(&registro,NULL);


    printf("\n\n");
    recorrer_en_orden(&idxArbol,printIndice,NULL);
    printf("\n\n");

    modificar_estado_alumno("alumnos.dat",registro.pos);

    pf = fopen("alumnos.dat","rb");
    if(!pf)
        return 1;
    fread(&alumno,sizeof(tAlumno),1,pf);
    while(!feof(pf))
    {
        printAlumno(&alumno,NULL);
        fread(&alumno,sizeof(tAlumno),1,pf);
    }

    pindice = fopen("nuevo_alumnos.idx","wb");
    if(!pindice)
        return 2;
    recorrer_en_orden(&idxArbol,accion_grabar_indice,pindice);
    fclose(pindice);


    printf("\n\nINDICE:\n");
    pindice = fopen("nuevo_alumnos.idx","rb");
    fread(&registro,sizeof(tRegistroIndice),1,pindice);
    while(!feof(pindice))
    {
        printIndice(&registro,NULL);
        fread(&registro,sizeof(tRegistroIndice),1,pindice);
    }

    fclose(pindice);

    vaciar_arbol(&idxArbol);
    recorrer_en_orden(&idxArbol,printIndice,NULL);


    return 0;
}

