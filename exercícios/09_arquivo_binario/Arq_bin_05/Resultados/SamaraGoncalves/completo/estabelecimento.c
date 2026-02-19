#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "vector.h"
#include "produto.h"
#include "estabelecimento.h"

/**
 * @brief Estrutura para representar um estabelecimento.
 */
struct Estabelecimento
{
    Vector *produtos;
};

/**
 * @brief Função para criar um novo estabelecimento.
 * @return Um ponteiro para o estabelecimento recém-criado. Se houver erro na alocação, o programa é encerrado.
 */
tEstabelecimento *CriaEstabelecimento()
{
    tEstabelecimento *e;

    e = (tEstabelecimento *)calloc(1, sizeof(tEstabelecimento));

    if (!e)
    {
        printf("Falha na alocação do estabelecimento.\n");
        exit(0);
    }

    e->produtos = VectorConstruct();

    if (!e->produtos)
    {
        printf("Falha na alocação do vetor do estabelecimento.\n");
        exit(0);
    }

    return e;
}

/**
 * @brief Função para destruir um estabelecimento.
 * @param estabelecimento Um ponteiro para o estabelecimento a ser destruído.
 */
void DestroiEstabelecimento(tEstabelecimento *estabelecimento)
{
    VectorDestroy(estabelecimento->produtos, (void *)DestroiProduto);
    free(estabelecimento);
}

/**
 * @brief Função para adicionar um produto a um estabelecimento.
 * @param estabelecimento Um ponteiro para o estabelecimento.
 * @param produto Um ponteiro para o produto a ser adicionado.
 */
void AdicionaProdutoEstabelecimento(tEstabelecimento *estabelecimento, tProduto *produto)
{
    VectorPushBack(estabelecimento->produtos, produto);
}

/**
 * @brief Função para ler um estabelecimento de um arquivo binário.
 * Inicialmente, deverá ser lido o nome do arquivo binário pela entrada padrão.
 * O arquivo binário deverá ser composto por um inteiro que representa a quantidade de produtos no estabelecimento, seguido pelos produtos.
 * @param estabelecimento Um ponteiro para o estabelecimento a ser lido.
 */
void LeEstabelecimento(tEstabelecimento *estabelecimento)
{
    int qtdProd = 0, i;
    char caminho[100];
    FILE *arquivo;
    tProduto *produto;

    scanf("%[^\n]\n", caminho);
    arquivo = fopen(caminho, "rb");

    fread(&qtdProd, sizeof(int), 1, arquivo);

    for (i = 0; i < qtdProd; i++)
    {
        produto = LeProduto(arquivo);
        AdicionaProdutoEstabelecimento(estabelecimento, produto);
    }

    fclose(arquivo);
}

/**
 * @brief Função para imprimir produtos que estão faltando em um estabelecimento no seguinte formato: Codigo;Nome;Preco
 * @param estabelecimento Um ponteiro para o estabelecimento.
 */
void ImprimeProdutosEmFaltaEstabelecimento(tEstabelecimento *estabelecimento)
{
    int i, falta = 0;

    printf("Produtos em falta:\nCodigo;Nome;Preco\n");
    for (i = 0; i < VectorSize(estabelecimento->produtos); i++)
    {
        if (!TemEstoqueProduto(VectorGet(estabelecimento->produtos, i)))
        {
            falta = 1;
            ImprimeProduto(VectorGet(estabelecimento->produtos, i));
        }
    }

    if (!falta)
    {
        printf("Nao ha produtos em falta!\n");
    }
}
