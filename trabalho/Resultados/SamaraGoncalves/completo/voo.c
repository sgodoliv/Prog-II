#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "voo.h"
#include "data.h"

struct Voo
{
    char codVoo[TAM_COD];
    char origem[TAM_STRING];
    char destino[TAM_STRING];
    char codAero[TAM_COD];
    Data *data;
    int horaSaida;
    int horaChegada;
    float precoVoo;
};

/*
Um voo, contém:
    Código do voo (string com no máximo 20 caracteres, ex: SM1234)
    Origem (string com no máximo 30 caracteres)
    Destino (string com no máximo 30 caracteres)
    Aeronave utilizada (referenciada pelo código cadastrado)
    Data do voo (seguindo padrão dd/mm/aaaa)
    Hora de saída (inteiro de 0 a 23)
    Hora de chegada (inteiro de 0 a 23)
    Preço do voo (float)
*/
Voo *criaVoo(char *codVoo, char *origem, char *destino, char *codAero, Data *data, int horaSaida, int horaChegada, float precoVoo)
{
    Voo *voo;

    voo = (Voo *)calloc(1, sizeof(Voo));

    strcpy(voo->codVoo, codVoo);
    strcpy(voo->origem, origem);
    strcpy(voo->destino, destino);
    strcpy(voo->codAero, codAero);
    voo->data = data;
    voo->horaSaida = horaSaida;
    voo->horaChegada = horaChegada;
    voo->precoVoo = precoVoo;

    return voo;
}

Voo *leVoo()
{
    char codVoo[TAM_COD];
    char origem[TAM_STRING];
    char destino[TAM_STRING];
    char codAero[TAM_COD];
    Data *data;
    int horaSaida;
    int horaChegada;
    float precoVoo;

    scanf("%[^\n]\n", codVoo);
    scanf("%[^\n]\n", origem);
    scanf("%[^\n]\n", destino);
    scanf("%[^\n]\n", codAero);
    data = leData();
    scanf("%d\n", &horaSaida);
    scanf("%d\n", &horaChegada);
    scanf("%f\n", &precoVoo);

    return criaVoo(codVoo, origem, destino, codAero, data, horaSaida, horaChegada, precoVoo);
}

void imprimeVoo(void *dado)
{
}

void desalocaVoo(void *dado)
{
    desalocaData(((Voo *)dado)->data);
    free(dado);
}

char *getCodVoo(void *dado)
{
    return ((Voo *)dado)->codVoo;
}

char *getCodAeroVoo(void *dado)
{
    return ((Voo *)dado)->codAero;
}

int getHoraSaidaVoo(void *dado)
{
    return ((Voo *)dado)->horaSaida;
}

int getHoraChegadaVoo(void *dado)
{
    return ((Voo *)dado)->horaChegada;
}

Data *getDataVoo(void *dado)
{
    return ((Voo *)dado)->data;
}

float getPrecoVoo(void *dado)
{
    return ((Voo *)dado)->precoVoo;
}