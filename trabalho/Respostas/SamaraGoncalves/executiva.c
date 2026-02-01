#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "executiva.h"

struct Executiva
{
    int nBagagens;
    char refEsp[TAM_PADRAO];
    char acess[TAM_PADRAO];
};

/**
 * @brief Cria uma nova reserva do tipo Executiva
 * @param nBagagens Número de bagagens permitidas
 * @param assentoEspecial Assento especial solicitado
 * @return Ponteiro para a nova reserva criada
 */
Executiva *criaExecutiva(int nBagagens, char *refEsp, char *acess)
{
    Executiva *exe;

    exe = (Executiva *)calloc(1, sizeof(Executiva));

    exe->nBagagens = nBagagens;
    strcpy(exe->refEsp, refEsp);
    strcpy(exe->acess, acess);

    return exe;
}

/**
 * @brief Lê os dados de uma reserva do tipo Executiva a partir da entrada padrão de acordo com a especificação do trabalho
 * @return Ponteiro para a nova reserva criada
 */
Executiva *leExecutiva()
{
    int nBagagens;
    char refEsp[TAM_PADRAO];
    char acess[TAM_PADRAO];

    scanf("%d\n", &nBagagens);
    scanf("%[^\n]\n", refEsp);
    scanf("%[^\n]\n", acess);

    return criaExecutiva(nBagagens, refEsp, acess);
}

/**
 * @brief Imprime os detalhes de uma reserva do tipo Executiva
 * @param dado Ponteiro genérico para a reserva do tipo Executiva
 */
void imprimeExecutiva(void *dado)
{
    printf("- Tipo: EXECUTIVA\n");
    printf("- Numero de Bagagens: %d\n", ((Executiva *)dado)->nBagagens);
    printf("- Refeicao Especial: %s\n", ((Executiva *)dado)->refEsp);
    printf("- Acesso ao Lounge: %s\n", ((Executiva *)dado)->acess);
}

/**
 * @brief Desaloca a memória associada a uma reserva do tipo Executiva
 * @param dado Ponteiro genérico para a reserva do tipo Executiva
 */
void desalocaExecutiva(void *dado)
{
    free(dado);
}

/**
 * @brief Obtém o número de bagagens permitidas em uma reserva do tipo Executiva
 * @param dado Ponteiro genérico para a reserva do tipo Executiva
 * @return Número de bagagens permitidas
 */
int getNumBagagensExecutiva(void *dado)
{
    return ((Executiva *)dado)->nBagagens;
}

/**
 * @brief Obtém o tipo da reserva do tipo Executiva
 * @return Caractere representando o tipo da reserva ('X' para Executiva)
 */
char getTipoExecutiva()
{
    return 'X';
}