#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "aeronave.h"

struct Aeronave
{
    char codAero[TAM_COD];
    char modelo[TAM_MODELO];
    int capacidade;
};

/*
Uma aeronave, contém:
    Código (string com no máximo 20 caracteres, ex: AZUL320, BOEING73)
    Modelo (string com no máximo 50 caracteres)
    Capacidade (número inteiro de assentos)
*/
Aeronave *criaAeronave(char *codAero, char *modelo, int capacidade)
{
    Aeronave *aero;

    aero = (Aeronave *)calloc(1, sizeof(Aeronave));

    strcpy(aero->codAero, codAero);
    strcpy(aero->modelo, modelo);
    aero->capacidade = capacidade;

    return aero;
}

Aeronave *leAeronave()
{
    char codAero[TAM_COD];
    char modelo[TAM_MODELO];
    int capacidade;

    scanf("[^\n]\n", codAero);
    scanf("[^\n]\n", modelo);
    scanf("%d\n", &capacidade);

    return criaAeronave(codAero, modelo, capacidade);
}

void imprimeAeronave(Aeronave *aero);

void desalocaAeronave(Aeronave *aero)
{
    free(aero);
}

int comparaCodAero(Aeronave *aero, char *codAero)
{
    if (!strcmp(aero->codAero, codAero))
    {
        return 1;
    }
    
    return 0;
}
