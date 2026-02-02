#ifndef _ATOR_H_
#define _ATOR_H_

typedef struct Ator Ator;

typedef void (*func_ptr_imprime)(void *dado);

typedef void (*func_ptr_desaloca)(void *dado);

typedef char *(*func_ptr_getString)(void *dado);

Ator *criaAtor(void *dado, func_ptr_imprime imprime, func_ptr_desaloca desaloca, func_ptr_getString getString);

void desalocaAtor(Ator *ator);

void imprimeAtor(Ator *ator);

char *getStringAtor(Ator *ator);

#endif // _DADO_H_