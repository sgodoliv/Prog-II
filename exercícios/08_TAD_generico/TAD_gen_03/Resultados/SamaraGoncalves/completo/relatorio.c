#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "relatorio.h"
#include "vector.h"
#include "aluno.h"

/**
 * @brief Imprime o relatorio de uma coleção de alunos.
 * O relatorio deve possuir a media das notas, porcentagem de alunos aprovados e porcentagem de cada gênero.
 *
 * @param alunos Ponteiro para o vetor de alunos.
 */
void ImprimeRelatorio(Vector *alunos)
{
    int i;
    float somaNotas = 0, nota, qtdMasc = 0, qtdFem = 0, qtdOut = 0, qtdAprov = 0, qtdAlunos;
    char gen;
    tAluno *aux;

    qtdAlunos = VectorSize(alunos);

    for (i = 0; i < qtdAlunos; i++)
    {
        aux = (tAluno *)(VectorGet(alunos, i));
        nota = GetNotaAluno(aux);
        gen = GetGeneroAluno(aux);

        if (nota >= 6)
        {
            qtdAprov++;
        }

        if (gen == 'M')
        {
            qtdMasc++;
        }
        else if (gen == 'F')
        {
            qtdFem++;
        }
        else
        {
            qtdOut++;
        }

        somaNotas += nota;
    }

    printf("Media das notas: %.2f\n", somaNotas / qtdAlunos);
    printf("Porcentagem de alunos aprovados: %.2f%%\n", qtdAprov * 100 / qtdAlunos);
    printf("Porcentagem de cada genero:\n");
    printf("Masculino: %.2f%%\n", qtdMasc * 100 / qtdAlunos);
    printf("Feminino: %.2f%%\n", qtdFem * 100 / qtdAlunos);
    printf("Outro: %.2f%%\n", qtdOut * 100 / qtdAlunos);

    return 0;
}
