#include <stdio.h>
#include "aluno.h"

int main()
{
    int qtd;
    Aluno **vetAlunos;
    Aluno **binAlunos;
    char nomeArq[] = "alunos.bin";

    printf("Digite o numero de alunos: ");
    scanf("%d\n", &qtd);
    vetAlunos = CriaVetorAlunos(qtd);

    LeAlunos(vetAlunos, qtd);
    SalvaAlunosBinario(vetAlunos, nomeArq, qtd);
    LiberaAlunos(vetAlunos, qtd);

    binAlunos = CriaVetorAlunos(qtd);
    CarregaAlunosBinario(binAlunos, nomeArq);
    ImprimeAlunos(binAlunos, qtd);
    LiberaAlunos(binAlunos, qtd);

    return 0;
}