#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "prime.h"

#define TAM_PADRAO 10
#define TAM_OPC 4

struct Prime
{
    int nBagagens;
    char tipoRef[TAM_PADRAO];
    char motorista[TAM_OPC];
};

/**
 * @brief Cria uma nova reserva do tipo Prime
 * @param nBagagens Número de bagagens permitidas
 * @param assentoEspecial Assento especial solicitado
 * @return Ponteiro para a nova reserva criada
 */
Prime *criaPrime(int nBagagens, char *tipoRef, char *motorista)
{
    Prime *pri;

    pri = (Prime *)calloc(1, sizeof(Prime));

    pri->nBagagens = nBagagens;
    strcpy(pri->tipoRef, tipoRef);
    strcpy(pri->motorista, motorista);

    return pri;
}

/**
 * @brief Lê os dados de uma reserva do tipo Prime a partir da entrada padrão de acordo com a especificação do trabalho
 * @return Ponteiro para a nova reserva criada
 */
Prime *lePrime()
{
    int nBagagens;
    char tipoRef[TAM_PADRAO];
    char motorista[TAM_OPC];

    scanf("%d\n", &nBagagens);
    scanf("%[^\n]\n", tipoRef);
    scanf("%[^\n]\n", motorista);

    return criaPrime(nBagagens, tipoRef, motorista);
}

/**
 * @brief Imprime os detalhes de uma reserva do tipo Prime
 * @param dado Ponteiro genérico para a reserva do tipo Prime
 */
void imprimePrime(void *dado)
{
    printf("- Tipo: PRIME\n");
    printf("- Numero de Bagagens: %d\n", ((Prime *)dado)->nBagagens);
    printf("- Refeicao: %s\n", ((Prime *)dado)->tipoRef);
    printf("- Motorista: %s\n", ((Prime *)dado)->motorista);
}

/**
 * @brief Desaloca a memória associada a uma reserva do tipo Prime
 * @param dado Ponteiro genérico para a reserva do tipo Prime
 */
void desalocaPrime(void *dado)
{
    free(dado);
}

/**
 * @brief Obtém o número de bagagens permitidas em uma reserva do tipo Prime
 * @param dado Ponteiro genérico para a reserva do tipo Prime
 * @return Número de bagagens permitidas
 */
int getNumBagagensPrime(void *dado)
{
    return ((Prime *)dado)->nBagagens;
}

/**
 * @brief Obtém o tipo da reserva do tipo Prime
 * @return Caractere representando o tipo da reserva ('P' para Prime)
 */
char getTipoPrime()
{
    return 'P';
}
