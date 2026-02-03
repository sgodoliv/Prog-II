#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "tripulante.h"
#include "data.h"

struct Tripulante
{
    char nome[TAM_NOME];
    char cpf[TAM_INFO];
    Data *dataNasc;
    char telefone[TAM_INFO];
    char genero[TAM_INFO];
    char cargo[TAM_INFO];
    int horas;
    float salario;
};

/*
Nome completo (string com no máximo 100 caracteres)
CPF (no formato: 000.000.000-00)
Data de nascimento (seguindo padrão dd/mm/aaaa)
Telefone (formato: (00)00000-0000)
Gênero (MASCULINO, FEMININO, OUTROS)
Cargo (PILOTO ou COMISSARIO)
Horas trabalhadas (inteiro)
Salário (float)
*/
Tripulante *criaTripulante(char *nome, char *cpf, Data *dataNasc, char *telefone, char *genero, char *cargo, int horas, float salario)
{
    Tripulante *trip;

    trip = (Tripulante *)calloc(1, sizeof(Tripulante));

    strcpy(trip->nome, nome);
    strcpy(trip->cpf, cpf);
    trip->dataNasc = dataNasc;
    strcpy(trip->telefone, telefone);
    strcpy(trip->genero, genero);
    strcpy(trip->cargo, cargo);
    trip->horas = horas;
    trip->salario = salario;

    return trip;
}

Tripulante *leTripulante()
{
    char nome[TAM_NOME];
    char cpf[TAM_INFO];
    Data *dataNasc;
    char telefone[TAM_INFO];
    char genero[TAM_INFO];
    char cargo[TAM_INFO];
    int horas;
    float salario;

    scanf("%[^\n]\n", nome);
    scanf("%[^\n]\n", cpf);
    dataNasc = leData();
    scanf("%[^\n]\n", telefone);
    scanf("%[^\n]\n", genero);
    scanf("%[^\n]\n", cargo);
    scanf("%d\n", &horas);
    scanf("%f\n", &salario);

    return criaTripulante(nome, cpf, dataNasc, telefone, genero, cargo, horas, salario);
}

void imprimeTripulante(void *dado)
{
    printf("- Nome: %s\n", ((Tripulante *)dado)->nome);
    printf("- CPF: %s\n", ((Tripulante *)dado)->cpf);
    printf("- Data de Nascimento: ");
    imprimeData(((Tripulante *)dado)->dataNasc);
    printf("- Telefone: %s\n", ((Tripulante *)dado)->telefone);
    printf("- Genero: %s\n", ((Tripulante *)dado)->genero);
    printf("- Cargo: %s\n", ((Tripulante *)dado)->cargo);
    printf("- Horas Trabalhadas: %d\n", ((Tripulante *)dado)->horas);
    printf("- Salario: %.2f\n", ((Tripulante *)dado)->salario);
    printf("======================\n");
}

void desalocaTripulante(void *dado)
{
    desalocaData(((Tripulante *)dado)->dataNasc);
    free(dado);
}

int comparaCPFTripulante(void *dado, char *cpf)
{
    if (!strcmp(((Tripulante *)dado)->cpf, cpf))
    {
        return 1;
    }

    return 0;
}

int getHorasTripulante(void *dado)
{
    return ((Tripulante *)dado)->horas;
}

char *getCPFTripulante(void *dado)
{
    return ((Tripulante *)dado)->cpf;
}

char *getNomeTripulante(void *dado)
{
    return ((Tripulante *)dado)->nome;
}
