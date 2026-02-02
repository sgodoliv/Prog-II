#ifndef _LISTA_H_
#define _LISTA_H_

#include "ator.h"

typedef struct Lista Lista;

Lista *criaLista();

void insereAtorNaLista(Lista *lista, void *dado, func_ptr_imprime imprime, func_ptr_desaloca desaloca, func_ptr_getString getString);

void desalocaLista(Lista *lista);

void imprimeLista(Lista *lista);

int getQntdAtoresLista(Lista *lista);

Ator *getAtorNaPosicaoLista(Lista *lista, int posicao);

#endif // _LISTA_H_