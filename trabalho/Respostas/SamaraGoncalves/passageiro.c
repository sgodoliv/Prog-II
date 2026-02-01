#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "passageiro.h"
#include "data.h"
#include "fila.h"

struct Passageiro
{
    char nome[TAM_NOME];
    char cpf[TAM_INFO];
    Data *dataNasc;
    char telefone[TAM_INFO];
    char genero[TAM_INFO];
    char fidelidade[TAM_INFO];
    int reservasConf;
};

/*
Nome completo (string com no máximo 100 caracteres)
CPF (no formato: 000.000.000-00)
Data de nascimento (seguindo padrão dd/mm/aaaa)
Telefone (formato: (00)00000-0000)
Gênero (MASCULINO, FEMININO, OUTROS)
Programa de fidelidade (BRONZE, PRATA ou OURO)
*/
Passageiro *criaPassageiro(char *nome, char *cpf, Data *dataNasc, char *telefone, char *genero, char *fidelidade)
{
    Passageiro *passa;

    passa = (Passageiro *)calloc(1, sizeof(Passageiro));

    strcpy(passa->nome, nome);
    strcpy(passa->cpf, cpf);
    passa->dataNasc = dataNasc;
    strcpy(passa->telefone, telefone);
    strcpy(passa->genero, genero);
    strcpy(passa->fidelidade, fidelidade);

    return passa;
}

Passageiro *lePassageiro()
{
    char nome[TAM_NOME];
    char cpf[TAM_INFO];
    Data *dataNasc;
    char telefone[TAM_INFO];
    char genero[TAM_INFO];
    char fidelidade[TAM_INFO];

    scanf("%[^\n]\n", nome);
    scanf("%[^\n]\n", cpf);
    dataNasc = leData();
    scanf("%[^\n]\n", telefone);
    scanf("%[^\n]\n", genero);
    scanf("%[^\n]\n", fidelidade);

    return criaPassageiro(nome, cpf, dataNasc, telefone, genero, fidelidade);
}

void *imprimePassageiro(void*dado, Fila *fila)
{
    setReservasConfirmadasPassageiro(((Passageiro*)dado), fila);

    printf("- Nome: %s\n", ((Passageiro*)dado)->nome);
    printf("- CPF: %s\n", ((Passageiro*)dado)->cpf);
    printf("- Data de Nascimento: ");
    imprimeData(((Passageiro*)dado)->dataNasc);
    printf("\n- Telefone: %s\n", ((Passageiro*)dado)->telefone);
    printf("- Genero: %s\n", ((Passageiro*)dado)->genero);
    printf("- Classe: %s\n", ((Passageiro*)dado)->fidelidade);
    printf("- Reservas Confirmadas: %d\n", ((Passageiro*)dado)->reservasConf);
    printf("======================\n");
}

void *desalocaPassageiro(void*dado)
{
    desalocaData(((Passageiro*)dado)->dataNasc);
    free(dado);
}

int comparaCPFPassageiro(void*dado, char *cpf)
{
    if (!strcmp(((Passageiro*)dado)->cpf, cpf))
    {
        return 1;
    }

    return 0;
}

char *getFidelidadePassageiro(void*dado)
{
    return ((Passageiro*)dado)->fidelidade;
}

void setReservasConfirmadasPassageiro(void*dado, Fila *fila)
{
    int i;

    for (i = 0; i < getQntdReservaFila(fila); i++)
    {
        if (comparaCPFPassageiro(((Passageiro*)dado)->cpf, getCPFSolicitanteReserva(getReservaNaPosicaoFila(fila, i))))
        {
            if (!strcmp(getStatusReserva(getReservaNaPosicaoFila(fila, i)), "CONFIRMADA"))
            {
                ((Passageiro*)dado)->reservasConf++;
            }
        }
    }
}