#ifndef _TRIPULANTE_H_
#define _TRIPULANTE_H_

#include "data.h"
#include "fila.h"

#define TAM_NOME 100
#define TAM_INFO 15

typedef struct Tripulante Tripulante;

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
Tripulante *criaTripulante(char *nome, char *cpf, Data *dataNasc, char *telefone, char *genero, char *cargo, int horas, float salario);

Tripulante *leTripulante();

void *imprimeTripulante(Tripulante *trip, Fila *fila);

void *desalocaTripulante(Tripulante *trip);

int comparaCPFTripulante(Tripulante *trip, char *cpf);

char *getFidelidadeTripulante(Tripulante *trip);

int QntdReservasConfirmadasTripulante(Tripulante *trip, Fila *fila);

#endif