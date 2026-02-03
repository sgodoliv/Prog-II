// bibliotecas do sistema
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// TAD's
#include "fila.h"
#include "economica.h"
#include "executiva.h"
#include "prime.h"
#include "data.h"
#include "aeronave.h"
#include "voo.h"
#include "passageiro.h"
#include "tripulante.h"
#include "lista.h"
#include "reserva.h"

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
        if (comparaCPFReserva(res, getCPFPassageiro(getDadoNaPosicaoLista(listaPassageiros, i))))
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

    if (requisitos >= 2)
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
    Voo *voo = NULL;
    Passageiro *passa = NULL;

    for (i = 0; i < getQntdDadosLista(listaVoos); i++)
    {
        if (strcmp(getCodigoVooReserva(res), getCodVoo(getDadoNaPosicaoLista(listaVoos, i))) == 0)
        {
            voo = getDadoNaPosicaoLista(listaVoos, i);
            break;
        }
    }

    for (i = 0; i < getQntdDadosLista(listaPassageiros); i++)
    {
        /* use index i (not constant 1) and check bounds via getDadoNaPosicaoLista */
        if (getDadoNaPosicaoLista(listaPassageiros, i) == NULL)
            continue;
        if (!strcmp(getCPFSolicitanteReserva(res), getCPFPassageiro(getDadoNaPosicaoLista(listaPassageiros, i))))
        {
            passa = getDadoNaPosicaoLista(listaPassageiros, i);
            break;
        }
    }

    preco = getPrecoVoo(voo);

    if (!strcmp(getFidelidadePassageiro(passa), "PRATA"))
    {
        preco -= (preco * 2) / 100;
    }
    else if (!strcmp(getFidelidadePassageiro(passa), "OURO"))
    {
        preco -= (preco * 5) / 100;
    }

    if (getTipoReserva(res) == 'E')
    {
        nBagagens = getNumBagagensEconomica(getDadoReserva(res));
    }
    else if (getTipoReserva(res) == 'X')
    {
        nBagagens = getNumBagagensExecutiva(getDadoReserva(res));
        preco += (preco * 30) / 100;
    }
    else if (getTipoReserva(res) == 'P')
    {
        nBagagens = getNumBagagensPrime(getDadoReserva(res));
        preco += (preco * 70) / 100;
    }

    preco += nBagagens * 50;

    setPrecoReserva(res, preco);
}

int main()
{
    // variaveis auxiliares
    char cpf[TAM_CPF];
    char cod[TAM_COD];
    int i, j, flag, horaChegada1, horaChegada2, horaSaida1, horaSaida2;
    float somaHoras = 0, somaIdade = 0, mediaHoras, mediaIdade;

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
    listaAeronaves = criaLista(imprimeAeronave, desalocaAeronave);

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
            for (i = 0; i < getQntdDadosLista(listaAeronaves); i++)
            {
                if (!strcmp(getCodAeronave(aero), getCodAeronave(getDadoNaPosicaoLista(listaAeronaves, i))))
                {
                    flag = 0;
                }
            }
            for (i = 0; i < getQntdDadosLista(listaVoos); i++)
            {
                if (!strcmp(getCodAeronave(aero), getCodVoo(getDadoNaPosicaoLista(listaVoos, i))))
                {
                    flag = 0;
                }
            }

            if (flag)
            {
                insereDadoNaLista(listaAeronaves, aero);
            }
            else
            {
                desalocaAeronave(aero);
            }
        }
        else if (opc == 'V') // cadastra voo
        {
            int requisito = 0;
            Voo *voo;
            voo = leVoo();

            for (i = 0; i < getQntdDadosLista(listaAeronaves); i++)
            {
                if (!strcmp(getCodAeroVoo(voo), getCodAeronave(getDadoNaPosicaoLista(listaAeronaves, i))))
                {
                    requisito = 1;
                }

                if (!strcmp(getCodVoo(voo), getCodAeronave(getDadoNaPosicaoLista(listaAeronaves, i))))
                {
                    flag = 0;
                }
            }

            if (requisito && flag)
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

            if (requisito && flag)
            {
                insereDadoNaLista(listaVoos, voo);
            }
            else
            {
                desalocaVoo(voo);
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
                printf("================================\n");
                printf("===== Consulta Reservas ========\n");
                printf("================================\n");
                imprimeFila(fila);
                printf("================================\n");
            }
            else if (!strcmp(acao, "PASSAGEIROS")) // imprime todos os passageiros na ordem de cadastro
            {
                printf("================================\n");
                printf("===== Banco de Passageiros =====\n");
                printf("================================\n");
                imprimeLista(listaPassageiros);
                printf("================================\n");
            }
            else if (!strcmp(acao, "TRIPULANTES")) // imprime todos os tripulantes na ordem de cadastro
            {
                printf("================================\n");
                printf("===== Banco de Tripulantes =====\n");
                printf("================================\n");
                imprimeLista(listaTripulantes);
                printf("================================\n");
            }
            else if (!strcmp(acao, "RANKING PASSAGEIROS")) // imprime todos os passageiros na ordem de mais reservas confirmadas (verificar empate)
            {
                int qtd = getQntdDadosLista(listaPassageiros);
                Passageiro *ranking[qtd];
                Passageiro *aux;
                int id_max, cont_j, cont_max;

                for (i = 0; i < qtd; i++)
                {
                    ranking[i] = getDadoNaPosicaoLista(listaPassageiros, i);
                }

                for (i = 0; i < qtd; i++)
                {
                    id_max = i;
                    for (j = i + 1; j < qtd; j++)
                    {
                        cont_j = getQntdResConfirmadasPassageiro(ranking[j]);
                        cont_max = getQntdResConfirmadasPassageiro(ranking[id_max]);

                        if (cont_j > cont_max)
                        {
                            id_max = j;
                        }
                        else if (cont_j == cont_max)
                        {
                            if (strcmp(getNomePassageiro(ranking[j]), getNomePassageiro(ranking[id_max])) < 0)
                            {
                                id_max = j;
                            }
                        }
                    }

                    if (id_max != i)
                    {
                        aux = ranking[i];
                        ranking[i] = ranking[id_max];
                        ranking[id_max] = aux;
                    }
                }

                printf("================================\n");
                printf("===== Ranking Passageiros =====\n");
                printf("================================\n");
                for (i = 0; i < qtd; i++)
                {
                    imprimePassageiro(ranking[i]);
                }
                printf("================================\n");
            }
            else if (!strcmp(acao, "RANKING TRIPULANTES")) // imprime todos os tripulantes na ordem de mais horas trabalhadas (verificar empate)
            {

                int qtd = getQntdDadosLista(listaTripulantes);
                Tripulante *ranking[qtd];
                Tripulante *aux;
                for (i = 0; i < qtd; i++)
                {
                    ranking[i] = getDadoNaPosicaoLista(listaTripulantes, i);
                }

                int cont_j = 0, cont_max = 0;
                for (i = 0; i < qtd; i++)
                {
                    int id_max = i;
                    for (j = i + 1; j < qtd; j++)
                    {
                        cont_j = getHorasTripulante(ranking[j]);
                        cont_max = getHorasTripulante(ranking[id_max]);

                        if (cont_j > cont_max)
                        {
                            id_max = j;
                        }
                        else if (cont_j == cont_max)
                        {
                            if (strcmp(getNomeTripulante(ranking[j]), getNomeTripulante(ranking[id_max])) < 0)
                            {
                                id_max = j;
                            }
                        }
                    }

                    if (id_max != i)
                    {
                        aux = ranking[i];
                        ranking[i] = ranking[id_max];
                        ranking[id_max] = aux;
                    }
                }

                printf("================================\n");
                printf("===== Ranking Tripulantes =====\n");
                printf("================================\n");
                for (i = 0; i < qtd; i++)
                {
                    imprimeTripulante(ranking[i]);
                }
                printf("================================\n");
            }
            else if (!strcmp(acao, "RELATORIO")) // imprime relatorio
            {

                for (i = 0; i < getQntdDadosLista(listaPassageiros); i++)
                {
                    somaIdade += getIdadePassageiro(getDadoNaPosicaoLista(listaPassageiros, i));
                }

                mediaIdade = somaIdade / getQntdDadosLista(listaPassageiros);

                for (i = 0; i < getQntdDadosLista(listaTripulantes); i++)
                {
                    somaHoras += getHorasTripulante(getDadoNaPosicaoLista(listaTripulantes, i));
                }

                mediaHoras = somaHoras / getQntdDadosLista(listaTripulantes);

                if (!getQntdDadosLista(listaTripulantes))
                {
                    mediaHoras = 0;
                }

                if (!getQntdDadosLista(listaPassageiros))
                {
                    mediaIdade = 0;
                }

                printf("=============================\n");
                printf("========= RELATORIO =========\n");
                printf("=============================\n");
                printf("- Aeronaves: %d\n", getQntdDadosLista(listaAeronaves));
                printf("- Voos: %d\n", getQntdDadosLista(listaVoos));
                printf("- Reservas: %d\n", getQntdReservaFila(fila));
                printf("- Reservas confirmadas: %d\n", getQntdReservasConfirmadasFila(fila));
                printf("- Passageiros: %d\n", getQntdDadosLista(listaPassageiros));
                printf("- Media de idade passageiros: %d\n", (int)mediaIdade);
                printf("- Tripulantes: %d\n", getQntdDadosLista(listaTripulantes));
                printf("- Media de horas trabalhadas: %d\n", (int)mediaHoras);
                printf("=============================\n");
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