/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Thiago Bitencourt Sancho
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1123
Data        : 05/12/2026
Objetivo    : aplicar dijkstra no desvio de rota
Uso de IA   : como usar o dijkstra e implementar 
-------------------------------------------------------------------------- */
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <limits.h>

#define MAX_CIDADES 250
#define INFINITO 100000000

void dijkstra(int adj[MAX_CIDADES][MAX_CIDADES], int vertices, int origem, int *pai, int *distancia) {
    bool maduro[vertices];
    
    for (int i = 0; i < vertices; i++) {
        maduro[i] = false;
        pai[i] = -1;
        distancia[i] = INFINITO;
    }
    
    pai[origem] = origem;
    distancia[origem] = 0;
    
    //laço principal
    for (int passo = 0; passo < vertices; passo++) {
        int menor_distancia = INFINITO;
        int menor_vertice = -1;
        
        for (int vertice_candidato = 0; vertice_candidato < vertices; vertice_candidato++) {
            if (!maduro[vertice_candidato] && distancia[vertice_candidato] < menor_distancia) {
                menor_distancia = distancia[vertice_candidato];
                menor_vertice = vertice_candidato;
            }
        }
        
        if (menor_vertice == -1 || menor_distancia == INFINITO) {
            break;
        }
        
        maduro[menor_vertice] = true;
        
        for (int vizinho = 0; vizinho < vertices; vizinho++) {
            int peso_aresta = adj[menor_vertice][vizinho];
            
            if (peso_aresta != INFINITO) {
                if (!maduro[vizinho]) {
                    if (distancia[menor_vertice] + peso_aresta < distancia[vizinho]) {
                        distancia[vizinho] = distancia[menor_vertice] + peso_aresta;
                        pai[vizinho] = menor_vertice;
                    }
                }
            }
        }
    }
}

int main(void) {
    int cidades, estradas, cidades_rotas, inicio;
    
    while (scanf("%d %d %d %d", &cidades, &estradas, &cidades_rotas, &inicio) == 4) {
        if (cidades == 0 && estradas == 0 && cidades_rotas == 0 && inicio == 0) {
            break;
        }
        
        int adj[MAX_CIDADES][MAX_CIDADES];
        
        for (int i = 0; i < cidades; i++) {
            for (int j = 0; j < cidades; j++) {
                adj[i][j] = INFINITO; 
            }
        }
        
        for (int i = 0; i < estradas; i++) {
            int x, y, custo;
            scanf("%d %d %d", &x, &y, &custo);
            
            if (x >= cidades_rotas && y >= cidades_rotas) {
                adj[x][y] = custo;
                adj[y][x] = custo;
            } else if (x >= cidades_rotas && y < cidades_rotas) {
                adj[x][y] = custo;
            } else if (x < cidades_rotas && y >= cidades_rotas) {
                adj[y][x] = custo;
            } else if (abs(x - y) == 1) {
                if (x < y) adj[x][y] = custo;
                else adj[y][x] = custo;
            }
        }
        
        int pai[cidades], distancia[cidades];
        
        dijkstra(adj, cidades, inicio, pai, distancia);
        
        printf("%d\n", distancia[cidades_rotas - 1]);
    }
    
    return 0;
}
