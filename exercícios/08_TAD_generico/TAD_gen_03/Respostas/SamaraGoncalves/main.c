#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "relatorio.h"
#include "vector.h"
#include "aluno.h"

int main()
{
    Vector *alunos;
    tAluno *aluno;
    int qtdAlunos, i;

    scanf("%d\n", &qtdAlunos);

    alunos = VectorConstruct();

    for (i = 0; i < qtdAlunos; i++)
    {
        aluno = CriaAluno();
        LeAluno(aluno);
        VectorPushBack(alunos, aluno);
    }

    ImprimeRelatorio(alunos);
    VectorDestroy(alunos, DestroiAluno);

    return 0;
}