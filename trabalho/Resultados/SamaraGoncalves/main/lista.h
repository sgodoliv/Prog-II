#ifndef _LISTA_H_
#define _LISTA_H_

typedef struct Lista Lista;

typedef void (*func_ptr_imprime)(void *dado);

typedef void (*func_ptr_desaloca)(void *dado);

Lista *criaLista(func_ptr_imprime imprime, func_ptr_desaloca desaloca);

void insereDadoNaLista(Lista *lista, void *dado);

void desalocaLista(Lista *lista);

void imprimeLista(Lista *lista);

int getQntdDadosLista(Lista *lista);

void *getDadoNaPosicaoLista(Lista *lista, int posicao);

#endif // _LISTA_H_