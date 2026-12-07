/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Thiago Bitencourt Sancho
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1148
Data        : 06/12/2026
Objetivo    : aplicar o dijkstra para saber a menor distancia 
Uso de IA   : usar o dijkstra
-------------------------------------------------------------------------- */
#include<stdio.h>
#include<stdlib.h>

void dijkstra(int **adj  , int vertices , int origem , int pai[] , int distancias[]){
	int maduro[vertices];
	
	for(int i = 0; i < vertices; i++){
		maduro[i] = 0;
		pai[i] = -1;
		distancias[i] = 100000000;
	}
	
	distancias[origem] = 0;
	pai[origem] = origem;
	
	
	for(int contador = 0; contador < vertices; contador++){
		int menor_distancia = 100000000;
		int menor_vertice = -1;
		
		for(int candidato = 0; candidato < vertices; candidato++){
			if(maduro[candidato] == 0 && distancias[candidato] < menor_distancia){
				menor_distancia = distancias[candidato];
				menor_vertice = candidato;
			} 
		}
		
		if(menor_vertice == -1 || menor_distancia == 100000000){
			break;
		}
		
		maduro[menor_vertice] = 1;
		
		for(int vizinho = 0; vizinho < vertices; vizinho++){
			int peso = adj[menor_vertice][vizinho];
			if(peso != 100000000){
				if(maduro[vizinho] == 0){
					if(distancias[menor_vertice]+peso < distancias[vizinho]){
						distancias[vizinho] = distancias[menor_vertice] + peso;
						pai[vizinho] = menor_vertice;
					}
				}
			}
		}
		
	}
}



int main(void){
	int vertices , arestas;
	
	while(scanf("%d %d" , &vertices , &arestas) && (vertices != 0 || arestas != 0)){
		
		int **adj = (int **) malloc(sizeof(int *) * vertices);
		int pai[vertices] , distancias[vertices];
		
		for(int i = 0; i < vertices; i++){
			adj[i] = (int *)malloc(sizeof(int) * vertices);
			for(int j = 0; j < vertices; j++){
				adj[i][j] = 100000000;
			}
		}
		
		
		int x , y , peso;
		
		for(int i = 0; i < arestas; i++){
			scanf("%d %d %d" , &x , &y , &peso);
			adj[x-1][y-1] = peso;
			if(adj[y-1][x-1] != 100000000){
				adj[x-1][y-1] = adj[y-1][x-1] = 0;
			}
		}
		
		int consultas;
		scanf("%d" , &consultas);
		
		int origem , destino;
		for(int i = 1; i<=consultas; i++){
			scanf("%d %d" , &origem , &destino);
			
			dijkstra(adj , vertices , origem-1 , pai , distancias);
			int dist = distancias[destino-1];
			
			if(dist == 100000000){
				printf("Nao e possivel entregar a carta\n");
			}else{
				printf("%d\n" , dist);
			}
		}
		printf("\n");	
	}
	
	
}
