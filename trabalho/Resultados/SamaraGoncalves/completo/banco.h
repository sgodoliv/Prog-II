#ifndef _BANCO_H_
#define _BANCO_H_

#include "fila.h"

typedef struct Banco Banco;

typedef void (*func_ptr_imp)(void *dado, Fila *fila);

typedef void (*func_ptr_des)(void *dado);

typedef char *(*func_ptr_getCPF)(void *dado);

Banco *criaBanco();

void inserePassoaNoBanco(Banco *banco, void *dado, func_ptr_imp imprime, func_ptr_des desaloca, func_ptr_getCPF getCPF);

void desalocaBanco(Banco *banco);

void imprimeBanco(Banco *banco);

#endif // _BANCO_H_