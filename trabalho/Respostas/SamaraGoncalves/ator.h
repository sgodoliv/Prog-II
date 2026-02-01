#ifndef _ATOR_H_
#define _ATOR_H_

typedef struct Ator Ator;

typedef void (*func_ptr_imprime)(void *dado);

typedef void (*func_ptr_desaloca)(void *dado);

Ator *criaAtor(void *dado, func_ptr_imprime imprime, func_ptr_desaloca desaloca);

void desalocaAtor(Ator *ator);

void imprimeAtor(Ator *ator);

#endif // _DADO_H_