#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "expressao.h"

int main() {
    char posFixa[512];

    printf("Calculadora de expressões (pos-fixa)\n");
    printf("Digite 'sair' para encerrar.\n\n");

    while(1) {
        printf("Digite a expressao pos-fixa: ");
        fgets(posFixa, sizeof(posFixa), stdin);

      
        posFixa[strcspn(posFixa, "\n")] = 0;

        if(strcmp(posFixa, "sair") == 0) break;

        char *infixa = getFormaInFixa(posFixa);
        if(!infixa) {
            printf("Erro na conversao para infixa!\n\n");
            continue;
        }

        float valor = getValorPosFixa(posFixa);
        printf("InFixa: %s\n", infixa);
        printf("Valor: %.5f\n\n", valor);
    }

    printf("Programa encerrado.\n");
    return 0;
}