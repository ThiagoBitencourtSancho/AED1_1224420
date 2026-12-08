/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Thiago Bitencourt Sancho
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1162
Data        : 07/12/2026
Objetivo    : Contar trocas para ordenar vagões
Dificuldade : Contar trocas mínimas na ordenação
Uso de IA   : Ajudar a fazer a inversao
-------------------------------------------------------------------------- */

#include <stdio.h>

int main(void) {
    int n;

    if (scanf("%d", &n) != 1) {
        return 0;
    }

    while (n--) {
        int l;
        scanf("%d", &l);

        int vagoes[55];
        for (int i = 0; i < l; i++) {
            scanf("%d", &vagoes[i]);
        }

        int trocas = 0;
        for (int i = 0; i < l - 1; i++) {
            for (int j = 0; j < l - 1 - i; j++) {
                if (vagoes[j] > vagoes[j + 1]) {
                    int aux = vagoes[j];
                    vagoes[j] = vagoes[j + 1];
                    vagoes[j + 1] = aux;
                    trocas++;
                }
            }
        }

        printf("Optimal train swapping takes %d swaps.\n", trocas);
    }

    return 0;
}
