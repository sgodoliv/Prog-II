#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "lista.h"
#include "ator.h"

#define TAM_LISTA 10

struct Lista
{
    void **atores;
    int qtdAtores;
    int tamLista;
};

Lista *criaLista()
{
    Lista *lista;

    lista = (Lista *)calloc(1, sizeof(Lista));
    lista->atores = calloc(TAM_LISTA, sizeof(void *));
    lista->tamLista = TAM_LISTA;

    return lista;
}

void insereAtorNaLista(Lista *lista, void *dado, func_ptr_imprime imprime, func_ptr_desaloca desaloca, func_ptr_getString getString)
{
    if (lista->qtdAtores == lista->tamLista - 1)
    {
        lista->tamLista += 10;
        lista->atores = realloc(lista->atores, lista->tamLista * sizeof(void *));
    }

    lista->atores[lista->qtdAtores] = criaAtor(dado, imprime, desaloca, getString);
    lista->qtdAtores++;
}

void desalocaLista(Lista *lista)
{
    int i;

    for (i = 0; i < lista->qtdAtores; i++)
    {
        desalocaAtor(lista->atores[i]);
    }

    free(lista);
}

void imprimeLista(Lista *lista)
{
    int i;

    for (i = 0; i < lista->qtdAtores; i++)
    {
        imprimeAtor(lista->atores[i]);
    }
}

int getQntdAtoresLista(Lista *lista)
{
    return lista->qtdAtores;
}

Ator *getAtorNaPosicaoLista(Lista *lista, int posicao)
{
    return lista->atores[posicao];
}