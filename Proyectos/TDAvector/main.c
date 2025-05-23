#include <stdio.h>
#include <stdlib.h>

typedef struct
{
    void* vec;
    size_t ce;
    size_t tam;
    size_t max_ce;
}tda_vector;

int crearvector(tda_vector* tda, size_t tam);
void destruirvector(tda_vector* tda);

int main()
{
    tda_vector vec;

    crearvector(&vec,sizeof(int));
    destruirvector(&vec);

    return 0;
}

int crearvector(tda_vector* tda, size_t tam)
{
    tda->ce=0;
    tda->max_ce=10;
    tda->tam=tam;
    tda->vec=malloc(tda->max_ce*tam);
    if(tda->vec)
        return 1;
    return 0;
}

void destruirvector(tda_vector* tda)
{
    free(tda->vec);
}
