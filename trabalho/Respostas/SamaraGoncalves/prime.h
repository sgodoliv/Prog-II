#ifndef _PRIME_H_
#define _PRIME_H_

typedef struct Prime Prime;

/**
 * @brief Cria uma nova reserva do tipo Prime
 * @param nBagagens Número de bagagens permitidas
 * @param assentoEspecial Assento especial solicitado
 * @return Ponteiro para a nova reserva criada
 */
Prime *criaPrime(int nBagagens, char *tipoRef, char *motorista);

/**
 * @brief Lê os dados de uma reserva do tipo Prime a partir da entrada padrão de acordo com a especificação do trabalho
 * @return Ponteiro para a nova reserva criada
 */
Prime *lePrime();

/**
 * @brief Imprime os detalhes de uma reserva do tipo Prime
 * @param dado Ponteiro genérico para a reserva do tipo Prime
 */
void imprimePrime(void *dado);

/**
 * @brief Desaloca a memória associada a uma reserva do tipo Prime
 * @param dado Ponteiro genérico para a reserva do tipo Prime
 */
void desalocaPrime(void *dado);

/**
 * @brief Obtém o número de bagagens permitidas em uma reserva do tipo Prime
 * @param dado Ponteiro genérico para a reserva do tipo Prime
 * @return Número de bagagens permitidas
 */
int getNumBagagensPrime(void *dado);

/**
 * @brief Obtém o tipo da reserva do tipo Prime
 * @return Caractere representando o tipo da reserva ('P' para Prime)
 */
char getTipoPrime();

#endif // _PRIME_H_