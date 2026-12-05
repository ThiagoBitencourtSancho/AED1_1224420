/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Thiago Bitencourt Sancho
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1201
Data        : 05/12/2026
Objetivo    : aplicar bst
Dificuldade : entradas e excluir
Uso de IA   : usei para pegar as entrads
-------------------------------------------------------------------------- */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct no {
    int valor;
    struct no *esq;
    struct no *dir; 
} no;

no *criar(int valor) {
    no *novo = (no *) malloc(sizeof(no));
    if (novo == NULL) return NULL;
    novo->dir = NULL;
    novo->esq = NULL;
    novo->valor = valor;
    return novo;
}

no *inserir(no *raiz, int valor) {
    if (raiz == NULL) return criar(valor);
    
    if (valor < raiz->valor) {
        raiz->esq = inserir(raiz->esq, valor);
    } else if (valor > raiz->valor) {
        raiz->dir = inserir(raiz->dir, valor);
    }
    
    return raiz;
}

no *remover(no *raiz, int valor) {
    if (raiz == NULL) return NULL;

    if (valor < raiz->valor) {
        raiz->esq = remover(raiz->esq, valor);
    } else if (valor > raiz->valor) {
        raiz->dir = remover(raiz->dir, valor);
    } else {
        // Caso 1 e Caso 2: 0 ou 1 filho
        if (raiz->esq == NULL) {
            no *temp = raiz->dir;
            free(raiz);
            return temp;
        } else if (raiz->dir == NULL) {
            no *temp = raiz->esq;
            free(raiz);
            return temp;
        }

        no *substituto = raiz->esq;
        while (substituto->dir != NULL) {
            substituto = substituto->dir;
        }

        raiz->valor = substituto->valor;
        raiz->esq = remover(raiz->esq, substituto->valor);
    }

    return raiz;
}

int existe(no *raiz, int valor) {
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
        printf("%d", raiz->valor);
        *primeiro = 0;
    } else {
        printf(" %d", raiz->valor);
    }
    infixa(raiz->dir, primeiro);
}

void prefixa(no *raiz, int *primeiro) {
    if (raiz == NULL) return;
    if (*primeiro) {
        printf("%d", raiz->valor);
        *primeiro = 0;
    } else {
        printf(" %d", raiz->valor);
    }
    prefixa(raiz->esq, primeiro);
    prefixa(raiz->dir, primeiro);
}

void posfixa(no *raiz, int *primeiro) {
    if (raiz == NULL) return;
    posfixa(raiz->esq, primeiro);
    posfixa(raiz->dir, primeiro);
    if (*primeiro) {
        printf("%d", raiz->valor);
        *primeiro = 0;
    } else {
        printf(" %d", raiz->valor);
    }
}

int main(void) {
    no *raiz = NULL;
    char comando[20];
    int valor;

    while (scanf("%s", comando) != EOF) {
        if (strcmp(comando, "I") == 0) {
            scanf("%d", &valor);
            raiz = inserir(raiz, valor);
        } else if (strcmp(comando, "R") == 0) {
            scanf("%d", &valor);
            raiz = remover(raiz, valor);
        } else if (strcmp(comando, "P") == 0) {
            scanf("%d", &valor);
            if (existe(raiz, valor)) {
                printf("%d existe\n", valor);
            } else {
                printf("%d nao existe\n", valor);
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
