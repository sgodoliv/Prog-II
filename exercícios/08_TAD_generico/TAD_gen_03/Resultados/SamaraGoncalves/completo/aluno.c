#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "vector.h"
#include "aluno.h"

struct Aluno
{
    char nome[50];
    float nota;
    char genero;
};

/**
 * @brief Aloca memoria para um aluno
 *
 * @return A estrutura tAluno inicializada. Caso não seja possível alocar memória, o programa é encerrado.
 */
tAluno *CriaAluno()
{
    tAluno *aluno;

    aluno = (tAluno *)calloc(1, sizeof(tAluno));

    if (!aluno)
    {
        printf("Falha na alocação de aluno.\n");
        exit(0);
    }

    return aluno;
}

/**
 * @brief Libera a memoria alocada para um aluno
 *
 * @param aluno Ponteiro para o aluno
 * Dica: Foi usado data_type para generalizar a funcao e usar na estrutura Vector. Por isso, é necessário fazer um cast para tAluno* dentro da função.
 */
void DestroiAluno(data_type aluno)
{
    free((tAluno *)aluno);
}

/**
 * @brief Le os dados de um aluno
 *
 * @param aluno Ponteiro para o aluno
 */
void LeAluno(tAluno *aluno)
{
    char nome[50];
    float nota;
    char genero;

    scanf("%[^;];%c;%f\n", nome, &genero, &nota);

    strcpy(aluno->nome, nome);
    aluno->nota = nota;
    aluno->genero = genero;
}

/**
 * @brief Retorna o genero de um aluno
 *
 * @param aluno Ponteiro para o aluno
 * @return char Genero do aluno
 */
char GetGeneroAluno(tAluno *aluno)
{
    return aluno->genero;
}

/**
 * @brief Retorna a nota de um aluno
 *
 * @param aluno Ponteiro para o aluno
 * @return float Nota do aluno
 */
float GetNotaAluno(tAluno *aluno)
{
    return aluno->nota;
}
