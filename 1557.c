/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Thiago Bitencourt Sancho
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1557
Data        : 03/12/2026
-------------------------------------------------------------------------- */
#include<stdio.h>
#include<stdbool.h>
#include<stdlib.h>


int contar_digitos(int numero) {
    int contador = 0;
    if (numero == 0) return 1;
    while (numero > 0) {
        contador++;
        numero /= 10;
    }
    return contador;
}

int main(void){
	int n;
	
	while(true){
		scanf("%d" , &n);
		
		if(n==0) break;
		
		int linhas , colunas;
		
		linhas = colunas = 1;
		
		int maior = 1;
		 
		for (int k = 0; k < (2 * n - 2); k++){ 
			maior *= 2;
		}
		
		int t = contar_digitos(maior);
		
		int **matriz = (int **)malloc(sizeof(int *) * n);
		
		for(int i = 0; i < n; i++){
			matriz[i] = (int *) malloc(sizeof(int) * n); 
		}
		
		for(int i = 0 ; i < n ; i++){
			linhas = colunas;
			for(int j = 0; j < n ; j++){
				
				matriz[i][j] = linhas;
				
				linhas *= 2;
			}
			colunas *= 2;
		}
		
		
		for(int i = 0; i < n; i++){
			for(int j = 0; j < n; j++){
				if(j == 0){
					printf("%*d" , t , matriz[i][j]);
				}else{
					printf(" %*d" , t , matriz[i][j]);
				}		
			}
			printf("\n");
		}
		
		
		for(int i = 0; i < n; i++){
			free(matriz[i]);
		}
		
		free(matriz);
		
		printf("\n");
	}
}
