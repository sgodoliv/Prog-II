#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "vector.h"

#define TAM_VECTOR 10

// typedef void *DataType; // void pointer
struct Vector
{
    int qtdElem;
    int tamVector;
    DataType *dados;
};

/**
 * @brief Cria um vetor vazio
 *
 * @return A estrutura Vector inicializada. Caso não seja possível alocar memória, o programa é encerrado.
 */
Vector *VectorConstruct()
{
    Vector *vetor;

    vetor = (Vector *)calloc(1, sizeof(Vector));

    if (!vetor)
    {
        printf("Falha na alocação do vetor.\n");
        exit(0);
    }

    vetor->tamVector = TAM_VECTOR;
    vetor->dados = (DataType *)calloc(vetor->tamVector, sizeof(DataType));

    if (!vetor->dados)
    {
        printf("Falha na alocação do vetor de dados.\n");
        exit(0);
    }

    return vetor;
}

/**
 * @brief Adiciona um elemento no final do vetor
 *
 * @param v Ponteiro para o vetor
 * @param val Valor a ser adicionado
 */
void VectorPushBack(Vector *v, DataType val)
{
    if (v->qtdElem == v->tamVector - 1)
    {
        v->tamVector += 10;
        v->dados = (DataType *)calloc(v->tamVector, sizeof(DataType));
    }

    v->dados[v->qtdElem] = val;
    v->qtdElem++;
}

/**
 * @brief Retorna o i-ésimo elemento do vetor
 *
 * @param v Ponteiro para o vetor
 * @param i Índice do elemento
 * @return DataType Elemento do vetor
 */
DataType VectorGet(Vector *v, int i)
{
    return v->dados[i];
}

/**
 * @brief Retorna o tamanho do vetor
 *
 * @param v Ponteiro para o vetor
 * @return int Tamanho do vetor
 */
int VectorSize(Vector *v)
{
    return v->qtdElem;
}

/**
 * @brief Libera a memória alocada para o vetor
 *
 * @param v Ponteiro para o vetor
 * @param destroy Função que libera a memória alocada para cada elemento do vetor
 */
void VectorDestroy(Vector *v, void (*destroy)(DataType))
{
    int i;

    for (i = 0; i < v->qtdElem; i++)
    {
        destroy(v->dados[i]);
    }
    free(v->dados);
    free(v);
}