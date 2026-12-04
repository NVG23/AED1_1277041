AED1_1277041
/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : <<<Nicolas Vendramin Gatti>>>
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1076
Data        : 03/12/2026
Objetivo    : Retornar a quantidade de movimentos para desenhar o labirinto
Dificuldade : <<<Ter a sacada de que basta criar uma variavel para o movimento e que a cada aresta adicionada sao 2 movimentos (ida e volta)>>>
Uso de IA   : <<<IA me mostrou essa sacada que nao tive na hora, com o codigo em si nao houve ajuda>>>
-------------------------------------------------------------------------- */
#include <stdio.h>
#include <stdlib.h>

int inserirgrafo(int **grafo, int x, int y){
    grafo[x][y] = 1;
    grafo[y][x] = 1;
}

void dfs(int **grafo,int *visitado, int origem,int v, int *movimentos){
    int i;
    visitado[origem] = 1;
    for (i=0;i<v;i++){
        if (grafo[origem][i] == 1 && visitado[i] == 0){
            (*movimentos)+=2;
            dfs(grafo,visitado,i,v,movimentos);
        }
    }
}

void limpar(int **grafo,int *visitado, int v){
    int i,j;
    for (i=0;i<v;i++){
        free(grafo[i]);
    }
    free(grafo);
    free(visitado);
}

int main(){
    int t,n,v,a,x,y;
    int i,j;
    int *visitado;
    int **grafo;
    int movimentos;

    scanf("%d", &t);
    while (t!=0){
        movimentos=0;
        scanf("%d", &n);
        scanf("%d %d", &v,&a);
        visitado = malloc(v*sizeof(int));
        grafo = malloc(v*sizeof(int *));
        for (i=0;i<v;i++){
            grafo[i] = malloc(v*sizeof(int));
        }

        //Zerar o grafo e o visitado
        for (i=0;i<v;i++){
            visitado[i] = 0;
            for(j=0;j<v;j++){
                grafo[i][j] = 0;
            }
        }

        for (i=0;i<a;i++){
            scanf("%d %d", &x,&y);
            inserirgrafo(grafo,x,y);
        }
        dfs(grafo,visitado,n,v,&movimentos);
        printf("%d\n", movimentos);
        limpar(grafo,visitado,v);
        t--;
    }
    return 0;
}
