// bibliotecas do sistema
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// TAD's
#include "fila.h"
#include "reserva.h"
#include "economica.h"
#include "executiva.h"
#include "prime.h"
#include "aeronave.h"
#include "voo.h"

// define's
#define ACAO 20
#define TAM_CPF 15
#define TAM_COD 20

// funcoes auxiliares
int processaReserva(void *listaPassageiros, void *listaVoos, Reserva *res)
{
    int i, requisitos = 0;

    for (i = 0; i < ((Passageiro *)listaPassageiros)->qtdPass; i++)
    {
        if (comparaCPFPassageiro(((Passageiro *)listaPassageiros)->passageiros[i], getCPFSolicitanteReserva(res)))
        {
            requisitos++;
        }
    }

    for (i = 0; i < ((Voo *)listaVoos)->qtdVoos; i++)
    {
        if (comparaCodigoVoo(((Voo *)listaVoos)->voos[i], getCodigoVooReserva(res)))
        {
            requisitos++;
        }
    }

    if (requisitos == 2)
    {
        return 1;
    }

    return 0;
}
void modificaPrecoReserva(void *listaPassageiros, void *listaVoos, Reserva *res)
{
    float preco = 0;

    if (getTipoReserva(res) == 'E')
    {
    }
    else if (getTipoReserva(res) == 'X')
    {
    }
    else if (getTipoReserva(res) == 'P')
    {
    }

    setPrecoReserva(res, preco);
}

int main()
{
    // variaveis auxiliares
    char cpf[TAM_CPF];
    char cod[TAM_COD];
    int i;

    // variaveis de interacao
    char opc;
    char acao[ACAO];
    char tipoRes[ACAO];

    // variaveis de manipulacao de dados
    Fila *fila;

    fila = criaFila();

    while (1)
    {
        scanf("%c\n", &opc);

        if (opc == 'P') // cadastra passageiros
        {
        }
        else if (opc == 'T') // cadastra tripulantes
        {
        }
        else if (opc == 'A') // cadastra aviao
        {
        }
        else if (opc == 'V') // cadastra voo
        {
        }
        else if (opc == 'R') // solicita reserva
        {
            scanf("%[^\n]\n", cpf);
            scanf("%[^\n]\n", cod);
            scanf("%[^\n]\n", tipoRes);

            if (!strcmp(tipoRes, "ECONOMICA"))
            {
                Economica *eco;
                eco = leEconomica();
                insereReservaNaFila(fila, cpf, cod, eco, getTipoEconomica, imprimeEconomica, desalocaEconomica, processaReserva);
            }
            else if (!strcmp(tipoRes, "EXECUTIVA"))
            {
                Executiva *exe;
                exe = leExecutiva();
                insereReservaNaFila(fila, cpf, cod, exe, getTipoExecutiva, imprimeExecutiva, desalocaExecutiva, processaReserva);
            }
            else if (!strcmp(tipoRes, "PRIME"))
            {
                Prime *prime;
                prime = lePrime();
                insereReservaNaFila(fila, cpf, cod, prime, getTipoPrime, imprimePrime, desalocaPrime, processaReserva);
            }
        }
        else if (opc == 'E') // acao
        {
            scanf("%[^\n]\n", acao);

            if (!strcmp(acao, "PROCESSA RESERVAS")) // inicia a fila de processamento
            {
                processaReservasNaFila(fila, listaPassageiros, listaVoos);
                for (i = 0; i < getQntdReservaFila(fila); i++)
                {
                    if (!strcmp(getStatusReserva(getReservaNaPosicaoFila(fila, i)), "CONFIRMADA"))
                    {
                        modificaPrecoReserva(listaPassageiros, listaVoos, getReservaNaPosicaoFila(fila, i));
                    }
                }
            }
            else if (!strcmp(acao, "CONSULTA RESERVAS")) // imprime todas as reservas no estado atual do programa
            {
                for (i = 0; i < getQntdReservaFila(fila); i++)
                {
                    imprimeReserva(getReservaNaPosicaoFila(fila, i));
                }
            }
            else if (!strcmp(acao, "PASSAGEIROS")) // imprime todos os passageiros na ordem de cadastro
            {
            }
            else if (!strcmp(acao, "TRIPULANTES")) // imprime todos os tripulantes na ordem de cadastro
            {
            }
            else if (!strcmp(acao, "RANKING PASSAGEIROS")) // imprime todos os passageiros na ordem de mais reservas confirmadas (verificar empate)
            {
            }
            else if (!strcmp(acao, "RANKING TRIPULANTES")) // imprime todos os tripulantes na ordem de mais horas trabalhadas (verificar empate)
            {
            }
            else if (!strcmp(acao, "RELATORIOS"))
            {
            }
        }
        else if (opc == 'F')
        {
            // LIBERA TUDOOO
            desalocaFila(fila);
            break;
        }
    }

    return 0;
}