/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Thiago Bitencourt Sancho
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1172
Data        : 03/12/2026
-------------------------------------------------------------------------- */
#include<stdio.h>
#include<stdlib.h>


typedef struct cel{
	int num;
	struct cel *prox;
} cel ;

void inserir(cel *cabeca , int valor){
	cel *nova = (cel *) malloc(sizeof(cel));
	nova->prox = NULL;
	nova->num = valor;
	
	if(cabeca->prox == NULL){
		cabeca->prox = nova;
		return;
	}
	cel *aux = cabeca->prox;
	
	while(aux->prox != NULL){
		aux = aux->prox;
	}
	
	aux->prox = nova;

}

int main(void){
	cel *cabeca = (cel *) malloc(sizeof(cel));
	cabeca->num = 0;
	cabeca->prox = NULL;
	
	int n;
	for(int cont = 1; cont <= 10; cont++){
		scanf("%d" , &n);
		
		inserir(cabeca , n);
	}
	
	cel *aux = cabeca->prox;
	int cont = 0;
	int saida;
	while(aux!=NULL){
		if(aux->num > 0) saida = aux->num;
		else saida = 1;
		printf("X[%d] = %d\n" , cont , saida);
		cont++;
		aux = aux->prox;
	}
	
}
