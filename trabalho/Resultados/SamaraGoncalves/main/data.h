#ifndef _DATA_H_
#define _DATA_H_

typedef struct Data Data;

Data *criaData(int dia, int mes, int ano);

Data *leData();

void imprimeData(Data *data);

void desalocaData(Data *data);

int retornaDiaMes(Data *data);

void garanteDataValida(Data *data);

int verificaBissexto(Data *data);

int calculaDiferencaAnos(Data *data);

int comparaData(Data *data1, Data *data2);

#endif // _DATA_H_