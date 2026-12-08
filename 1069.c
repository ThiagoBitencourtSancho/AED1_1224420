/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Thiago Bitencourt Sancho
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1069
Data        : 07/12/2026
Objetivo    : contar diamentes 
Uso de IA   :   
-------------------------------------------------------------------------- */

#include<stdio.h>
#include<stdlib.h>
#include<string.h>
typedef struct Cel {
	char valor;
	struct Cel *prox;
} Cel ;


Cel *criar(char valor){
	Cel *novo = (Cel *)malloc(sizeof(Cel));
	novo->valor = valor;
	novo->prox = NULL;
	
	return novo;
}

void empilhar(Cel *cabeca , char valor){
	Cel *novo = criar(valor);
	
	novo->prox = cabeca->prox;
	cabeca->prox = novo;
}

int desempilhar(Cel *cabeca){
	if(cabeca->prox == NULL) return 0;
	Cel *lixo = cabeca->prox;
	char valor = lixo->valor;
	
	cabeca->prox = lixo->prox;
	free(lixo);
	
	return 1;
}


int main(void){
	
	int n;
	scanf("%d" , &n);
	for(int c = 1; c <= n; c++){
		char entrada[1000];
	
		scanf(" %s" , entrada);
		
		Cel *cabeca = criar('1');
		
		int n = strlen(entrada);
		
		int contador = 0;
		
		
		for(int i = 0; i < n; i++){
			if(entrada[i] == '<'){
				empilhar(cabeca , '<');
			}
			
			if(entrada[i] == '>'){
				if(desempilhar(cabeca) == 1){
					contador++;
				}
			}
			
			
		}
		
		printf("%d\n" , contador);
		
	}
	
	
}
