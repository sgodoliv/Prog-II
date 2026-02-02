#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ator.h"

struct Ator
{
    void *dado;
    func_ptr_imprime imprime;
    func_ptr_desaloca desaloca;
    func_ptr_getString getString;
};

Ator *criaAtor(void *dado, func_ptr_imprime imprime, func_ptr_desaloca desaloca, func_ptr_getString getString)
{
    Ator *ator;

    ator = (Ator *)calloc(1, sizeof(Ator));

    ator->dado = dado;
    ator->imprime = imprime;
    ator->desaloca = desaloca;
    ator->getString = getString;

    return ator;
}

void desalocaAtor(Ator *ator)
{
    ator->desaloca(ator->dado);
    free(ator);
}

void imprimeAtor(Ator *ator)
{
    ator->imprime(ator->dado);
}

char *getStringAtor(Ator *ator)
{
    return ator->getString(ator->dado);
}