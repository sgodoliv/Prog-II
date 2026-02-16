#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "base_alunos.h"

int main()
{
    char nomeArquivo[100];
    tBaseAlunos *base;

    scanf("%[^\n]\n", nomeArquivo);

    base = CriarBaseAlunos();
    LerBaseAlunos(base, nomeArquivo);
    printf("Coeficiente de Rendimento Medio da base de alunos: %.2f\n", GetCoeficienteRendimentoMedioBaseAlunos(base));
    DestruirBaseAlunos(base);

    return 0;
}