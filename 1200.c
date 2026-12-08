/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Thiago Bitencourt Sancho
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1200
Data        : 07/12/2026
Objetivo    : operacoes em bst
Dificuldade : entradas 
Uso de IA   : usei para pegar as entradas
-------------------------------------------------------------------------- */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct no {
    char valor;
    struct no *esq;
    struct no *dir;
} no;

no *criar(char valor) {
    no *novo = (no *) malloc(sizeof(no));
    if (novo == NULL) return NULL;
    novo->valor = valor;
    novo->esq = NULL;
    novo->dir = NULL;
    return novo;
}

no *inserir(no *raiz, char valor) {
    if (raiz == NULL) return criar(valor);
    
    if (valor < raiz->valor) {
        raiz->esq = inserir(raiz->esq, valor);
    } else if (valor > raiz->valor) {
        raiz->dir = inserir(raiz->dir, valor);
    }
    
    return raiz;
}

int existe(no *raiz, char valor) {
    no *atual = raiz;
    while (atual != NULL) {
        if (atual->valor == valor) return 1;
        if (valor > atual->valor) atual = atual->dir;
        else atual = atual->esq;
    }
    return 0;
}

void infixa(no *raiz, int *primeiro) {
    if (raiz == NULL) return;
    infixa(raiz->esq, primeiro);
    if (*primeiro) {
        printf("%c", raiz->valor);
        *primeiro = 0;
    } else {
        printf(" %c", raiz->valor);
    }
    infixa(raiz->dir, primeiro);
}

void prefixa(no *raiz, int *primeiro) {
    if (raiz == NULL) return;
    if (*primeiro) {
        printf("%c", raiz->valor);
        *primeiro = 0;
    } else {
        printf(" %c", raiz->valor);
    }
    prefixa(raiz->esq, primeiro);
    prefixa(raiz->dir, primeiro);
}

void posfixa(no *raiz, int *primeiro) {
    if (raiz == NULL) return;
    posfixa(raiz->esq, primeiro);
    posfixa(raiz->dir, primeiro);
    if (*primeiro) {
        printf("%c", raiz->valor);
        *primeiro = 0;
    } else {
        printf(" %c", raiz->valor);
    }
}

int main(void) {
    no *raiz = NULL;
    char comando[20];
    char valor;

    while (scanf("%s", comando) != EOF) {
        if (strcmp(comando, "I") == 0) {
            scanf(" %c", &valor);
            raiz = inserir(raiz, valor);
        } else if (strcmp(comando, "P") == 0) {
            scanf(" %c", &valor);
            if (existe(raiz, valor)) {
                printf("%c existe\n", valor);
            } else {
                printf("%c nao existe\n", valor);
            }
        } else if (strcmp(comando, "INFIXA") == 0) {
            int primeiro = 1;
            infixa(raiz, &primeiro);
            printf("\n");
        } else if (strcmp(comando, "PREFIXA") == 0) {
            int primeiro = 1;
            prefixa(raiz, &primeiro);
            printf("\n");
        } else if (strcmp(comando, "POSFIXA") == 0) {
            int primeiro = 1;
            posfixa(raiz, &primeiro);
            printf("\n");
        }
    }

    return 0;
}
