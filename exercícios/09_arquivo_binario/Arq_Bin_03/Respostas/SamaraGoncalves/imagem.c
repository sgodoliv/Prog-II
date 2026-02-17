#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "imagem.h"

// typedef enum {
//     FLOAT = 0,
//     INT = 1
// } Tipo;

/**
 * @brief Estrutura para representar uma imagem.
 */
struct tImagem
{
    int linhas;
    int colunas;
    int numBytes;
    Tipo tipo;
    void *pixels;
};

/**
 * @brief Função para ler uma imagem de um arquivo binário e aloca-la na memória.
 * A função também armazena o número de bytes lidos na estrutura Imagem.
 * @param path O caminho para o arquivo de imagem.
 * @return Um ponteiro para a imagem lida. Se houver erro (de leitura ou alocação de memória), a função imprime uma mensagem de erro e termina o programa.
 */
Imagem *LerImagem(const char *caminho)
{
    Imagem *img;
    FILE *arquivo;
    int tam, i;

    arquivo = fopen(caminho, "rb");

    if (!arquivo)
    {
        printf("Falha na abertura do arquivo.\n");
        exit(0);
    }

    img = (Imagem *)calloc(1, sizeof(Imagem));

    if (!img)
    {
        printf("Falha na alocação da imagem.\n");
        exit(0);
    }

    img->numBytes += fread(&img->linhas, sizeof(int), 1, arquivo);
    img->numBytes += fread(&img->colunas, sizeof(int), 1, arquivo);
    img->numBytes += fread(&img->tipo, sizeof(int), 1, arquivo);

    tam = img->linhas * img->colunas;

    if (img->tipo == INT)
    {
        img->pixels = calloc(tam, sizeof(int));
    }
    else if (img->tipo == FLOAT)
    {
        img->pixels = calloc(tam, sizeof(float));
    }

    if (!img->pixels)
    {
        printf("Falha na alocação do vetor de pixels.\n");
        exit(0);
    }

    int inteiro;
    int *vetorInt;
    float flutuante;
    float *vetorFloat;

    if (img->tipo == INT)
    {
        vetorInt = (int *)img->pixels;
    }
    else if (img->tipo == FLOAT)
    {
        vetorFloat = (float *)img->pixels;
    }

    for (i = 0; i < tam; i++)
    {
        if (img->tipo == INT)
        {
            img->numBytes += fread(&inteiro, sizeof(int), 1, arquivo);

            vetorInt[i] = inteiro;
        }
        else if (img->tipo == FLOAT)
        {
            img->numBytes += fread(&flutuante, sizeof(float), 1, arquivo);

            vetorFloat[i] = flutuante;
        }
    }

    fclose(arquivo);
    return img;
}

/**
 * @brief Função para destruir uma imagem.
 * @param img A imagem a ser destruída.
 */
void DestruirImagem(Imagem *img)
{
    if (img->tipo == INT)
    {
        free((int *)img->pixels);
    }
    else if (img->tipo == FLOAT)
    {
        free((float *)img->pixels);
    }

    free(img);
}

/**
 * @brief Função para obter o número de bytes lidos de uma imagem.
 * @param img A imagem.
 * @return O número de bytes lidos.
 */
int ObterNumeroBytesLidos(Imagem *img)
{
    return img->numBytes;
}

/**
 * @brief Função para imprimir uma imagem.
 * @param img A imagem.
 */
void ImprimirImagem(Imagem *img)
{
    int i, j = 0, tam;
    int *vetorInt;
    float *vetorFloat;

    tam = img->linhas * img->colunas;

    if (img->tipo == INT)
    {
        vetorInt = (int *)img->pixels;
    }
    else if (img->tipo == FLOAT)
    {
        vetorFloat = (float *)img->pixels;
    }

    for (i = 0; i < tam; i++)
    {

        if (img->tipo == INT)
        {
            printf("%d ", vetorInt[i]);
        }
        else if (img->tipo == FLOAT)
        {
            printf("%.2f ", vetorFloat[i]);
        }

        j++;
        if (j == img->colunas)
        {
            printf("\n");
            j = 0;
        }
    }
}