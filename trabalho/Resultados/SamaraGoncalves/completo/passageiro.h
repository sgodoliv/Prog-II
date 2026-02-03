#ifndef _PASSAGEIRO_H_
#define _PASSAGEIRO_H_

#include "data.h"
#include "fila.h"

#define TAM_NOME 100
#define TAM_INFO 15

typedef struct Passageiro Passageiro;

/*
Nome completo (string com no máximo 100 caracteres)
CPF (no formato: 000.000.000-00)
Data de nascimento (seguindo padrão dd/mm/aaaa)
Telefone (formato: (00)00000-0000)
Gênero (MASCULINO, FEMININO, OUTROS)
Programa de fidelidade (BRONZE, PRATA ou OURO)
*/
Passageiro *criaPassageiro(char *nome, char *cpf, Data *dataNasc, char *telefone, char *genero, char *fidelidade);

Passageiro *lePassageiro();

void imprimePassageiro(void *dado);

void incrementaReservasConfirmadasPassageiro(void *dado);

void desalocaPassageiro(void *dado);

char *getFidelidadePassageiro(void *dado);

char *getCPFPassageiro(void *dado);

char *getNomePassageiro(void *dado);

int getQntdResConfirmadasPassageiro(void* dado);

int getIdadePassageiro(void *dado);

#endif