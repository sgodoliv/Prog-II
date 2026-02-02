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
#include "data.h"
#include "aeronave.h"
#include "voo.h"
#include "passageiro.h"
#include "tripulante.h"
#include "lista.h"

// define's
#define ACAO 20
#define TAM_CPF 15
#define TAM_COD 20

// funcoes auxiliares
int processaReservaMain(void *listaPassageiros, void *listaVoos, Reserva *res)
{
    int i, requisitos = 0;

    for (i = 0; i < getQntdDadosLista(listaPassageiros); i++)
    {
        if (!strcmp(getCPFSolicitanteReserva(res), getCPFPassageiro(getDadoNaPosicaoLista(listaPassageiros, 1))))
        {
            requisitos++;
        }
    }

    for (i = 0; i < getQntdDadosLista(listaVoos); i++)
    {
        if (!strcmp(getCodigoVooReserva(res), getCodVoo(getDadoNaPosicaoLista(listaVoos, i))))
        {
            requisitos++;
        }
    }

    if (requisitos == 2)
    {
        setStatusReserva(res, "CONFIRMADA");
        return 1;
    }

    setStatusReserva(res, "CANCELADA");
    return 0;
}
void modificaPrecoReserva(void *listaPassageiros, void *listaVoos, Reserva *res)
{
    int i, nBagagens = 0;
    float preco = 0;
    Voo *voo;
    Passageiro *passa;

    for (i = 0; i < getQntdDadosLista(listaVoos); i++)
    {
        if (!strcmp(getCodigoVooReserva(res), getCodVoo(getDadoNaPosicaoLista(listaVoos, i))))
        {
            voo = getDadoNaPosicaoLista(listaVoos, i);
            break;
        }
    }

    for (i = 0; i < getQntdDadosLista(listaPassageiros); i++)
    {
        if (!strcmp(getCPFSolicitanteReserva(res), getCPFPassageiro(getDadoNaPosicaoLista(listaPassageiros, 1))))
        {
            passa = getDadoNaPosicaoLista(listaPassageiros, 1);
            break;
        }
    }

    preco = getPrecoVoo(voo);

    if (getTipoReserva(res) == 'X')
    {
        nBagagens = getNumBagagensEconomica(res);
    }
    else if (getTipoReserva(res) == 'X')
    {
        nBagagens = getNumBagagensExecutiva(res);
        preco += (preco * 30) / 100;
    }
    else if (getTipoReserva(res) == 'P')
    {
        nBagagens = getNumBagagensPrime(res);
        preco += (preco * 70) / 100;
    }

    preco += nBagagens * 50;

    if (!strcmp(getFidelidadePassageiro(passa), "PRATA"))
    {
        preco -= (preco * 2) / 100;
    }
    else if (!strcmp(getFidelidadePassageiro(passa), "OURO"))
    {
        preco -= (preco * 5) / 100;
    }

    setPrecoReserva(res, preco);
}

int main()
{
    // variaveis auxiliares
    char cpf[TAM_CPF];
    char cod[TAM_COD];
    int i, j, flag, horaChegada1, horaChegada2, horaSaida1, horaSaida2;

    // variaveis de interacao
    char opc;
    char acao[ACAO];
    char tipoRes[ACAO];

    // variaveis de manipulacao de dados
    Fila *fila;
    Lista *listaPassageiros;
    Lista *listaTripulantes;
    Lista *listaVoos;
    Lista *listaAeronaves;

    // alocacao de variaveis
    fila = criaFila();
    listaPassageiros = criaLista(imprimePassageiro, desalocaPassageiro);
    listaTripulantes = criaLista(imprimeTripulante, desalocaTripulante);
    listaVoos = criaLista(imprimeVoo, desalocaVoo);

    while (1)
    {
        flag = 1;
        scanf("%c\n", &opc);

        if (opc == 'P') // cadastra passageiros
        {
            Passageiro *passa;
            passa = lePassageiro();
            for (i = 0; i < getQntdDadosLista(listaPassageiros); i++)
            {
                if (!strcmp(getCPFPassageiro(getDadoNaPosicaoLista(listaPassageiros, i)), getCPFPassageiro(passa)))
                {
                    flag = 0;
                }
            }
            for (i = 0; i < getQntdDadosLista(listaTripulantes); i++)
            {
                if (!strcmp(getCPFTripulante(getDadoNaPosicaoLista(listaTripulantes, i)), getCPFPassageiro(passa)))
                {
                    flag = 0;
                }
            }
            if (flag)
            {
                insereDadoNaLista(listaPassageiros, passa);
            }
            else
            {
                desalocaPassageiro(passa);
            }
        }
        else if (opc == 'T') // cadastra tripulantes
        {
            Tripulante *trip;
            trip = leTripulante();
            for (i = 0; i < getQntdDadosLista(listaTripulantes); i++)
            {
                if (!strcmp(getCPFTripulante(getDadoNaPosicaoLista(listaTripulantes, i)), getCPFTripulante(trip)))
                {
                    flag = 0;
                }
            }
            for (i = 0; i < getQntdDadosLista(listaPassageiros); i++)
            {
                if (!strcmp(getCPFPassageiro(getDadoNaPosicaoLista(listaPassageiros, i)), getCPFTripulante(trip)))
                {
                    flag = 0;
                }
            }

            if (flag)
            {
                insereDadoNaLista(listaTripulantes, trip);
            }
            else
            {
                desalocaTripulante(trip);
            }
        }
        else if (opc == 'A') // cadastra aeronave
        {
            Aeronave *aero;
            aero = leAeronave();
            insereDadoNaLista(listaAeronaves, aero);
        }
        else if (opc == 'V') // cadastra voo
        {
            Aeronave *aero;
            aero = NULL;
            Voo *voo;
            voo = leVoo();

            for (i = 0; i < getQntdDadosLista(listaAeronaves); i++)
            {
                if (!strcmp(getCodAeroVoo(voo), getCodAeronave(getDadoNaPosicaoLista(listaAeronaves, i))))
                {
                    aero = getDadoNaPosicaoLista(listaAeronaves, i);
                }

                if (!strcmp(getCodVoo(voo), getCodAeronave(getDadoNaPosicaoLista(listaAeronaves, i))))
                {
                    flag = 0;
                }
            }

            if (aero && flag) // se achou uma aeronave com o código certo
            {
                for (i = 0; i < getQntdDadosLista(listaVoos); i++)
                {
                    if (!strcmp(getCodVoo(voo), getCodVoo(getDadoNaPosicaoLista(listaVoos, i))))
                    {
                        flag = 0;
                    }
                    if (!strcmp(getCodAeroVoo(voo), getCodAeroVoo(getDadoNaPosicaoLista(listaVoos, i))))
                    {
                        if (comparaData(getDataVoo(voo), getDataVoo(getDadoNaPosicaoLista(listaVoos, i))))
                        {
                            horaChegada1 = getHoraChegadaVoo(voo);
                            horaSaida1 = getHoraSaidaVoo(voo);
                            horaChegada2 = getHoraChegadaVoo(getDadoNaPosicaoLista(listaVoos, i));
                            horaSaida2 = getHoraSaidaVoo(getDadoNaPosicaoLista(listaVoos, i));

                            if (!((horaSaida1 < horaSaida2 && horaChegada1 < horaSaida2) || (horaSaida1 > horaChegada2 && horaChegada1 > horaChegada2)))
                            {
                                flag = 0;
                            }
                        }
                    }
                }
            }

            if (flag)
            {
                insereDadoNaLista(listaVoos, voo);
            }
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
                insereReservaNaFila(fila, cpf, cod, eco, getTipoEconomica, imprimeEconomica, desalocaEconomica, processaReservaMain);
            }
            else if (!strcmp(tipoRes, "EXECUTIVA"))
            {
                Executiva *exe;
                exe = leExecutiva();
                insereReservaNaFila(fila, cpf, cod, exe, getTipoExecutiva, imprimeExecutiva, desalocaExecutiva, processaReservaMain);
            }
            else if (!strcmp(tipoRes, "PRIME"))
            {
                Prime *prime;
                prime = lePrime();
                insereReservaNaFila(fila, cpf, cod, prime, getTipoPrime, imprimePrime, desalocaPrime, processaReservaMain);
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
                        for (j = 0; j < getQntdDadosLista(listaPassageiros); j++)
                        {
                            if (!strcmp(getCPFSolicitanteReserva(getReservaNaPosicaoFila(fila, i)), getCPFPassageiro(getDadoNaPosicaoLista(listaPassageiros, 1))))
                            {
                                incrementaReservasConfirmadasPassageiro(getDadoNaPosicaoLista(listaPassageiros, 1));
                            }
                        }
                    }
                }
            }
            else if (!strcmp(acao, "CONSULTA RESERVAS")) // imprime todas as reservas no estado atual do programa
            {
                imprimeFila(fila);
            }
            else if (!strcmp(acao, "PASSAGEIROS")) // imprime todos os passageiros na ordem de cadastro
            {
                imprimeLista(listaPassageiros);
            }
            else if (!strcmp(acao, "TRIPULANTES")) // imprime todos os tripulantes na ordem de cadastro
            {
                imprimeLista(listaTripulantes);
            }
            else if (!strcmp(acao, "RANKING PASSAGEIROS")) // imprime todos os passageiros na ordem de mais reservas confirmadas (verificar empate)
            {
            }
            else if (!strcmp(acao, "RANKING TRIPULANTES")) // imprime todos os tripulantes na ordem de mais horas trabalhadas (verificar empate)
            {
            }
            else if (!strcmp(acao, "RELATORIOS")) // imprime relatorio
            {
            }
        }
        else if (opc == 'F')
        {
            // LIBERA TUDOOO
            desalocaFila(fila);
            desalocaLista(listaPassageiros);
            desalocaLista(listaTripulantes);
            desalocaLista(listaVoos);
            desalocaLista(listaAeronaves);
            break;
        }
    }

    return 0;
}