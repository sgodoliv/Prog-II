#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "lista.h"

#define TAM_LISTA 10

struct Lista
{
    void **vetor;
    func_ptr_desaloca desaloca;
    func_ptr_imprime imprime;
    int qtdDados;
    int tamLista;
};

Lista *criaLista(func_ptr_imprime imprime, func_ptr_desaloca desaloca)
{
    Lista *lista;

    lista = (Lista *)calloc(1, sizeof(Lista));
    lista->vetor = calloc(TAM_LISTA, sizeof(void *));
    lista->tamLista = TAM_LISTA;
    lista->desaloca = desaloca;
    lista->imprime = imprime;
    lista->qtdDados = 0;

    return lista;
}

void insereDadoNaLista(Lista *lista, void *dado)
{
    if (lista->qtdDados >= lista->tamLista)
    {
        lista->tamLista += 10;
        lista->vetor = realloc(lista->vetor, lista->tamLista * sizeof(void *));
    }

    lista->vetor[lista->qtdDados] = dado;
    lista->qtdDados++;
}

void desalocaLista(Lista *lista)
{
    int i;

    for (i = 0; i < lista->qtdDados; i++)
    {
        lista->desaloca(lista->vetor[i]);
    }

    free(lista->vetor);
    free(lista);
}

void imprimeLista(Lista *lista)
{
    int i;

    for (i = 0; i < lista->qtdDados; i++)
    {
        lista->imprime(lista->vetor[i]);
    }
}

int getQntdDadosLista(Lista *lista)
{
    return lista->qtdDados;
}

void *getDadoNaPosicaoLista(Lista *lista, int posicao)
{
    return lista->vetor[posicao];
}