/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Thiago Bitencourt Sancho
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1068
Data        : 07/12/2026
Objetivo    : Verificar balanço de parênteses
Dificuldade : Tratar fechamento com pilha vazia
Uso de IA   : código com pilha
-------------------------------------------------------------------------- */

#include <stdio.h>
#include <stdlib.h>

typedef struct cel {
    char caractere;
    struct cel *prox;
} cel;

void empilhar(char c, cel *pilha) {
    cel *nova = (cel *) malloc(sizeof(cel));
    if (nova == NULL) exit(1);
    nova->caractere = c;
    nova->prox = pilha->prox;
    pilha->prox = nova;
}

int desempilhar(cel *pilha) {
    if (pilha->prox == NULL) {
        return 0;
    }
    cel *remover = pilha->prox;
    pilha->prox = remover->prox;
    free(remover);
    return 1;
}

void limparPilha(cel *pilha) {
    while (pilha->prox != NULL) {
        desempilhar(pilha);
    }
}

int main(void) {
    char expressao[1005];
    cel *pilha = (cel *) malloc(sizeof(cel));
    if (pilha == NULL) return 1;
    pilha->prox = NULL;

    while (scanf(" %1004[^\r\n]", expressao) == 1) {
        limparPilha(pilha);
        int correto = 1;

        for (int i = 0; expressao[i] != '\0'; i++) {
            if (expressao[i] == '(') {
                empilhar('(', pilha);
            } else if (expressao[i] == ')') {
                if (!desempilhar(pilha)) {
                    correto = 0;
                    break;
                }
            }
        }

        if (correto && pilha->prox == NULL) {
            printf("correct\n");
        } else {
            printf("incorrect\n");
        }
    }

    limparPilha(pilha);
    free(pilha);
    return 0;
}
