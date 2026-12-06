/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Thiago Bitencourt Sancho
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1081
Data        : 06/12/2026
Objetivo    :aplicar o dfs 
Uso de IA   : usar o dfs  
-------------------------------------------------------------------------- */

#include <stdio.h>
#include <stdlib.h>

int dfs(int **adj, int vertices, int atual, int visitados[], int espacos) {
    visitados[atual] = 1;
    int imprimiu = 0;

    for (int vizinho = 0; vizinho < vertices; vizinho++) {
        if (adj[atual][vizinho] == 1) {
            imprimiu = 1;
            
            for (int i = 0; i < espacos; i++) {
                printf(" ");
            }

            if (!visitados[vizinho]) {
                printf("%d-%d pathR(G,%d)\n", atual, vizinho, vizinho);
                dfs(adj, vertices, vizinho, visitados, espacos + 2);
            } 
            else {
                printf("%d-%d\n", atual, vizinho);
            }
        }
    }

    return imprimiu;
}

int main(void) {
    int casos;
    if (scanf("%d", &casos) != 1) return 0;

    for (int contador = 1; contador <= casos; contador++) {
        int vertices, arestas;
        scanf("%d %d", &vertices, &arestas);

        int **adj = (int **)malloc(sizeof(int *) * vertices);
        int *visitados = (int *)malloc(sizeof(int) * vertices);

        for (int i = 0; i < vertices; i++) {
            visitados[i] = 0;
            adj[i] = (int *)malloc(sizeof(int) * vertices);
            for (int j = 0; j < vertices; j++) {
                adj[i][j] = 0;
            }
        }

        int x, y;
        for (int i = 0; i < arestas; i++) {
            scanf("%d %d", &x, &y);
            adj[x][y] = 1; 
        }

        printf("Caso %d:\n", contador);

        for (int i = 0; i < vertices; i++) {
           
		    if (!visitados[i]) {
                
                if (dfs(adj, vertices, i, visitados, 2)) {
                    printf("\n");
                }
            }
            
        }

        for (int i = 0; i < vertices; i++) {
            free(adj[i]);
        }
        free(adj);
        free(visitados);
    }

    return 0;
}
