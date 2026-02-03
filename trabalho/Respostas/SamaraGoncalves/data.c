#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "data.h"

#define DIA_BASE 10
#define MES_BASE 12
#define ANO_BASE 2025

struct Data
{
    int dia;
    int mes;
    int ano;
};

Data *criaData(int dia, int mes, int ano)
{
    Data *data;

    data = (Data *)calloc(1, sizeof(Data));

    data->dia = dia;
    data->mes = mes;
    data->ano = ano;

    // garanteDataValida(data);

    return data;
}

Data *leData()
{
    int dia, mes, ano;

    /* Read date in format dd/mm/yyyy. Avoid trailing '\n' in format string which
       can make scanf wait for a non-whitespace character. */
    scanf("%d/%d/%d\n", &dia, &mes, &ano);

    return criaData(dia, mes, ano);
}

void imprimeData(Data *data)
{
    printf("%d/%d/%d\n", data->dia, data->mes, data->ano);
}

void desalocaData(Data *data)
{
    free(data);
}

// int retornaDiaMes(Data *data)
// {
//     if (data->mes == 1)
//     {
//         return 31;
//     }
//     else if (data->mes == 2)
//     {
//         if (verificaBissexto(data))
//         {
//             return 29;
//         }
//         else
//         {
//             return 28;
//         }
//     }
//     else if (data->mes == 3)
//     {
//         return 31;
//     }
//     else if (data->mes == 4)
//     {
//         return 30;
//     }
//     else if (data->mes == 5)
//     {
//         return 31;
//     }
//     else if (data->mes == 6)
//     {
//         return 30;
//     }
//     else if (data->mes == 7)
//     {
//         return 31;
//     }
//     else if (data->mes == 8)
//     {
//         return 31;
//     }
//     else if (data->mes == 9)
//     {
//         return 30;
//     }
//     else if (data->mes == 10)
//     {
//         return 31;
//     }
//     else if (data->mes == 11)
//     {
//         return 30;
//     }
//     else if (data->mes == 12)
//     {
//         return 31;
//     }

//     return 0;
// }

// void garanteDataValida(Data *data)
// {
//     if (data->mes > 12)
//     {
//         data->mes = 12;
//     }
//     else if (data->mes < 1)
//     {
//         data->mes = 1;
//     }

//     if (data->dia > retornaDiaMes(data))
//     {
//         data->dia = retornaDiaMes(data);
//     }
//     else if (data->dia < 1)
//     {
//         data->dia = 1;
//     }
// }

// int verificaBissexto(Data *data)
// {
//     if (!(data->ano % 4) || (!(data->ano % 100) && !(data->ano % 400)))
//     {
//         return 1;
//     }

//     return 0;
// }

int calculaDiferencaAnos(Data *data)
{
    int idade;

    /* Standard age calculation: subtract 1 if birthday hasn't occurred yet
       in the current year. Current date is (DIA_BASE/MES_BASE/ANO_BASE). */
    idade = ANO_BASE - data->ano;
    if (data->mes > MES_BASE || (data->mes == MES_BASE && data->dia > DIA_BASE))
    {
        idade--;
    }

    return idade;
}

int comparaData(Data *data1, Data *data2)
{
    if ((data1->dia == data2->dia) && (data1->mes == data2->mes) && (data1->ano == data2->ano))
    {
        return 1;
    }

    return 0;
}
