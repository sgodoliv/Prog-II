#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "aluno.h"
#include "base_alunos.h"

/**
 * @brief Estrutura para representar uma base de alunos.
 */
struct BaseAlunos
{
    int qtdAlunos;
    tAluno **alunos;
};

/**
 * @brief Função para criar uma nova base de alunos.
 *
 * @return Um ponteiro para a base de alunos recém-criada. Se houver erro na alocação de memória, o programa é encerrado.
 */
tBaseAlunos *CriarBaseAlunos()
{
    tBaseAlunos *base;
    int qtdAlunos;

    base = (tBaseAlunos *)calloc(1, sizeof(tBaseAlunos));

    if (!base)
    {
        printf("Erro de alocação da base de alunos.\n");
        exit(0);
    }

    return base;
}

/**
 * @brief Função para destruir uma base de alunos.
 *
 * @param baseAlunos A base de alunos a ser destruída.
 */
void DestruirBaseAlunos(tBaseAlunos *baseAlunos)
{
    int i;

    for (i = 0; i < baseAlunos->qtdAlunos; i++)
    {
        DestruirAluno(baseAlunos->alunos[i]);
    }
    free(baseAlunos->alunos);
    free(baseAlunos);
}

/**
 * @brief Função para ler uma base de alunos de um arquivo binário.
 *
 * @param baseAlunos A base de alunos para ler o arquivo.
 * @param nomeArquivo O nome do arquivo a ser lido.
 */
void LerBaseAlunos(tBaseAlunos *baseAlunos, char *nomeArquivo)
{
    int i;
    FILE *arqAlunos;

    arqAlunos = fopen(nomeArquivo, "rb");

    fread(&baseAlunos->qtdAlunos, sizeof(int), 1, arqAlunos);

    baseAlunos->alunos = (tAluno **)calloc(baseAlunos->qtdAlunos, sizeof(tAluno *));

    if (!arqAlunos)
    {
        printf("Erro ao abrir o arquivo.\n");
        exit(0);
    }
    if (!baseAlunos->alunos)
    {
        printf("Erro na alocação do vetor alunos.\n");
        exit(0);
    }

    for (i = 0; i < baseAlunos->qtdAlunos; i++)
    {
        baseAlunos->alunos[i] = LeAluno(arqAlunos);
    }

    fclose(arqAlunos);
}

/**
 * @brief Função para obter o coeficiente de rendimento médio de uma base de alunos.
 *
 * @param baseAlunos A base de alunos para obter o coeficiente de rendimento médio.
 * @return O coeficiente de rendimento médio da base de alunos.
 */
float GetCoeficienteRendimentoMedioBaseAlunos(tBaseAlunos *baseAlunos)
{
    float soma = 0;
    int i;

    for (i = 0; i < baseAlunos->qtdAlunos; i++)
    {
        soma += GetCoeficienteRendimentoAluno(baseAlunos->alunos[i]);
    }

    if (baseAlunos->qtdAlunos != 0)
    {
        return soma / baseAlunos->qtdAlunos;
    }
    else
    {
        return 0;
    }
}