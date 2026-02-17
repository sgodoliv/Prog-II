#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "imagem.h"

int main()
{
    char nomeArq[100];
    Imagem *img;

    scanf("%[^\n]\n", nomeArq);

    img = LerImagem(nomeArq);

    printf("Numero de bytes lidos: %d\n", ObterNumeroBytesLidos(img));
    ImprimirImagem(img);
    DestruirImagem(img);

    return 0;
}