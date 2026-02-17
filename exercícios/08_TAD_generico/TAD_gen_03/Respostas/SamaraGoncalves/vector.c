#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "vector.h"

#define TAM_VETOR 10

struct Vector
{
    int tamVetor;
    int qtdElem;
    data_type *dado;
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
    vetor->dado = (data_type *)calloc(TAM_VETOR, sizeof(data_type));
    vetor->tamVetor = TAM_VETOR;

    if (!vetor || !vetor->dado)
    {
        printf("Vetor não alocado.\n");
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
void VectorPushBack(Vector *v, data_type val)
{
    if (v->qtdElem == v->tamVetor - 1)
    {
        v->tamVetor += 10;
        v->dado = (data_type *)realloc(v->dado, sizeof(data_type) * v->tamVetor);
    }
    v->dado[v->qtdElem] = val;
    v->qtdElem++;
}

/**
 * @brief Retorna o i-ésimo elemento do vetor
 *
 * @param v Ponteiro para o vetor
 * @param i Índice do elemento
 * @return data_type Elemento do vetor
 */
data_type VectorGet(Vector *v, int i)
{
    return v->dado[i];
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
void VectorDestroy(Vector *v, void (*destroy)(data_type))
{
    int i;

    for (i = 0; i < v->tamVetor; i++)
    {
        destroy(v->dado[i]);
    }
    free(v->dado);
    free(v);
}
