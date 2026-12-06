/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Thiago Bitencourt Sancho
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1082
Data        : 05/12/2026
Objetivo    : aplicar dfs grafos desconecos
Uso de IA   : usar o dfs  
-------------------------------------------------------------------------- */
#include<stdio.h>

void dfs(int adj[26][26] , int atual , int visitados[] , int ligacoes[]){
	
	visitados[atual] = 1;
	
	ligacoes[atual] = 1;
	
	for(int vizinho = 0; vizinho < 26; vizinho++){
		if(adj[atual][vizinho] == 1 && visitados[vizinho] == 0){
			dfs(adj , vizinho , visitados , ligacoes);
		} 
	}
}

int main(void){
	
	int casos;
	
	scanf("%d" , &casos);
	
	for(int contador = 1; contador<=casos; contador++){
		int vertices , arestas;
		scanf("%d %d" , &vertices , &arestas);
		
		int adj[26][26] = {0};
		
		char x , y;
		for(int i = 0; i < arestas; i++){
			scanf(" %c %c" , &x , &y);
			
			adj[x-97][y-97] = 1;
			adj[y-97][x-97] = 1;
				
		}
		
		int visitados[26];
		
		for(int i = 0; i < vertices; i++) visitados[i] = 0;
		
		printf("Case #%d:\n" , contador);
		
		int ver = 0;
		int grafos = 0;
		
		for(int i = 0; i < vertices; i++){
			int ligacoes[26];
			
			for(int j = 0; j<26; j++) ligacoes[j] = 0;
			
			
			if(visitados[i] == 0){
				
				grafos++;
				dfs(adj , i , visitados , ligacoes);
				
				for(int j = 0; j < 26 ; j++){
					if(ligacoes[j] == 1){
						
						char saida = 'a' + j;
						printf("%c,", saida);
					}
				}
				
				ver = 1;
			}
			if(ver == 1) printf("\n");
			ver = 0;
		}
		
		printf("%d connected components\n" , grafos);
		
		printf("\n");
	}
	
	
}
