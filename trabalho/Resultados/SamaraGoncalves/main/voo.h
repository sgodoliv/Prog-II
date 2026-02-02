#ifndef _VOO_H_
#define _VOO_H_

#include "data.h"

#define TAM_STRING 30
#define TAM_COD 20

typedef struct Voo Voo;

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
Voo *criaVoo(char *codVoo, char *origem, char *destino, char *codAero, Data *data, int horaSaida, int horaChegada, float precoVoo);

Voo *leVoo();

void imprimeVoo(void *dado);

void desalocaVoo(void *dado);

char *getCodVoo(void *dado);

char *getCodAeroVoo(void *dado);

int getHoraSaidaVoo(void *dado);

int getHoraChegadaVoo(void *dado);

Data *getDataVoo(void *dado);

float getPrecoVoo(void *dado);

#endif // _VOO_H_