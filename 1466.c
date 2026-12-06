/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Thiago Bitencourt Sancho
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1466
Data        : 06/12/2026
Objetivo    : aplicar dfs com bst
Uso de IA   : aplicar o bst 
-------------------------------------------------------------------------- */

#include <stdio.h>
#include <stdlib.h>

typedef struct No {
    int valor;
    struct No *esq;
    struct No *dir;
} No;

No *criar(int valor) {
    No *novo = (No *)malloc(sizeof(No));
    if (novo == NULL) return NULL;
    
    novo->valor = valor;
    novo->esq = novo->dir = NULL;
    
    return novo;
}

No *inserir(No *raiz, int valor, int **adj, int posicoes[], int idx_novo) {
    No *novo = criar(valor);
    
    if (novo == NULL) return raiz;
    if (raiz == NULL) return novo;
    
    No *atual = raiz;
    No *aux = NULL;
    
    while (atual != NULL) {
        aux = atual;
        if (valor >= atual->valor) 
            atual = atual->dir;
        else 
            atual = atual->esq;
    }
    
    int idx_pai = -1;
    for (int j = 0; j < idx_novo; j++) {
        if (posicoes[j] == aux->valor) {
            idx_pai = j;
            break;
        }
    }
    
    // Registra a aresta direcionada: PAI -> FILHO na matriz
    if (idx_pai != -1) {
        adj[idx_pai][idx_novo] = 1;
    }
    
    if (valor >= aux->valor) 
        aux->dir = novo;
    else 
        aux->esq = novo;
    
    return raiz;
}

// 3. BFS para percorrer a Matriz respeitando Esquerda -> Direita
void bfs(int **adj, int vertices, int origem, int posicoes[]) {
    int visitado[vertices];
    for (int i = 0; i < vertices; i++) visitado[i] = 0;
    
    int fila[vertices], inicio = 0, fim = 0;
    
    visitado[origem] = 1;
    fila[fim++] = origem;
    
    int primeiro = 1;

    while (inicio < fim) {
        int atual = fila[inicio++]; 
        
        if (primeiro) {
            printf("%d", posicoes[atual]);
            primeiro = 0;
        } else {
            printf(" %d", posicoes[atual]);
        }
        
        // Buscar primeiro o filho da ESQUERDA (valor menor que o atual)
        for (int vizinho = 0; vizinho < vertices; vizinho++) {
            if (adj[atual][vizinho] == 1 && !visitado[vizinho] && posicoes[vizinho] < posicoes[atual]) {
                visitado[vizinho] = 1;
                fila[fim++] = vizinho;
            }
        }
        
        //  Buscar depois o filho da DIREITA (valor maior/igual ao atual)
        for (int vizinho = 0; vizinho < vertices; vizinho++) {
            if (adj[atual][vizinho] == 1 && !visitado[vizinho] && posicoes[vizinho] >= posicoes[atual]) {
                visitado[vizinho] = 1;
                fila[fim++] = vizinho;
            }
        }
    }
    printf("\n");
}

//  auxiliar para liberar a memÃ³ria da Ã¡rvore
void liberar_arvore(No *raiz) {
    if (raiz != NULL) {
        liberar_arvore(raiz->esq);
        liberar_arvore(raiz->dir);
        free(raiz);
    }
}

int main(void) {
    int repeticoes;
    if (scanf("%d", &repeticoes) != 1) return 0;
    
    for (int contador = 1; contador <= repeticoes; contador++) {
        int vertices;
        scanf("%d", &vertices);
        
        int **adj = (int **)malloc(sizeof(int *) * vertices);
        int posicoes[vertices];
        
        for (int i = 0; i < vertices; i++) {
            adj[i] = (int *)calloc(vertices, sizeof(int)); 
        }
        
        int primeiro_valor;
        scanf("%d", &primeiro_valor);
        posicoes[0] = primeiro_valor;
        
        No *raiz = criar(primeiro_valor);
        
        for (int i = 1; i < vertices; i++) {
            int valor;
            scanf("%d", &valor);
            posicoes[i] = valor;    
            inserir(raiz, valor, adj, posicoes, i);
        }
        
        printf("Case %d:\n", contador);
        bfs(adj, vertices, 0, posicoes);
        printf("\n"); 
        
        liberar_arvore(raiz);
        for (int i = 0; i < vertices; i++) free(adj[i]);
        free(adj);
    }
    
    return 0;
}
