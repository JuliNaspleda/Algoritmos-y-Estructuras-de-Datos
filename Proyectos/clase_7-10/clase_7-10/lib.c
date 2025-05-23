#include <stdio.h>

//factorial recursiva

int factorial(int n)
{
    if(n<=1) //caso base
        return 1;
    return n*factorial(n-1);
}


/*
recursivo:
es menos complejo
es menos performante
no es ideal para muchas llamadas a la misma funcion (mucha memoria)


iterativo:
es mas complejo
es mas performante

*/


// 1,1,2,3,5,8,13,21,34,55,89
int fibonacci(int n)//recursiva (no conviene)
{
    if(n<=2)
        return 1;
    return fibonacci(n-1)+fibonacci(n-2);
}

void reves(int n)
{
    if(n==0)
        return;
    printf("%d",n%10);
    reves(n/10);
}

void derecho(int n)
{
    if(n==0)
        return;
    derecho(n/10);
    printf("%d", n%10);
}

// n=1234 imprime 12344321
void espejar(int n)
{
    derecho(n);
    reves(n);
}
//1234, 123 resto 4, 12 resto 3, 1 resto 2, 1 resto 0



//ARBOLES

/*
grafo:
    -no dirigido (sin flechita, puede ir y venir)
    -conexo
    -acíclico (sin bucles)

elementos:
    -nodos
    -aristas

ENTRE DOS NODOS SOLO DEBE EXISTIR UN ÚNICO CAMINO

el nodo raiz es el punto de entrada al arbol, y es un nodo padre
no tiene padres

los nodos de abajo de todo son las hojas, y son nodos hijos

los nodos intermedios son padres e hijos
solo puede tener un padre, sino sería cíclico

los nodos hijos del mismo padre son hermanos

todo nodo es raiz de su subarbol


en un arbol binario se puede tener a lo sumo dos hijos por cada padre


el nivel arranca en cero, pero altura empieza en uno
el nivel es la cantidad de saltos que tengo que dar desde mi nodo raiz para llegar a un determinado nodo

la altura es el numero de nivel maximo + 1

para una determinada altura del arbol, la cantidad maxima de nodos es:
(2 elevado a la altura)-1


ARBOL BINARIO DE BÚSQUEDA (BST)
todo lo que esté a la izquierda de un nodo debe ser menor y lo que esté a la derecha debe ser mayor
ejemplo:
           28
    12           50
7       13   34      89
    11

dados datos en un archivo, insertar en un arbol manera ordenada
para eso el nodo raiz deberia ser la media

TIPOS DE RECORRIDOS
-preorden  RID
-inorden   IRD
-posorden  IDR

pre,in y pos me dice en que momento debo leer la raiz

           -F-
    -B-           G-
A       -D-          -I
    C        E   H

PREORDEN: FBADCEGIH
INORDEN:  ABCDEFGHI
POSORDEN: ACEDBHIGF


                    -F-
        -B-                      G-
    A       -D-                      -I
        C       E              H

inorden es la peor manera de insertar secuencialmente en el arbol
preorden nos permite descomponer el arbol y rearmarlo sosteniendo la estructura que tenia al principio



//TRABAJO PRÁCTICO

TDA LRU (Least Recently Used) Cache

va a ser una lista simple o doble que va a tener un máximo de elementos

los que usé más recientemente van a estar al principio de la lista
si la lista esta llena, cuando tenga que meter uno que no está en la lista debo
eliminar el último porque es el que hace más tiempo que no uso

*/

