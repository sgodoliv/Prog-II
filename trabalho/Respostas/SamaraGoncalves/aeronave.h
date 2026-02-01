#ifndef _AERONAVE_H_
#define _AERONAVE_H_

#define TAM_MODELO 50
#define TAM_COD 20

typedef struct Aeronave Aeronave;

/*
Uma aeronave, contém:
    Código (string com no máximo 20 caracteres, ex: AZUL320, BOEING73)
    Modelo (string com no máximo 50 caracteres)
    Capacidade (número inteiro de assentos)
*/
Aeronave *criaAeronave(char *codAero, char *modelo, int capacidade);

Aeronave *leAeronave();

void imprimeAeronave(void *dado);

void desalocaAeronave(void *dado);

int comparaCodAero(void *dado, char *codaAero);

#endif // _AERONAVE_H_