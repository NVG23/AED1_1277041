AED1_1277041
/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : <<<Nicolas Vendramin Gatti>>>
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1610
Data        : 04/12/2026
Objetivo    : Receber o percurso infixo e prefixo e retornar o percurso posfixo
Dificuldade : <<<Nenhuma, pois ja tinha feito um exercicio muito parecido antes>>>
Uso de IA   : <<<Usei a IA para me ajudar na questao do while quando ele nao fornece o numero de casos e para me lembrar qual a funcao que conta os elementos da string>>>
-------------------------------------------------------------------------- */

#include <stdio.h>
#include <string.h>

void posfixa(char prefixo[], char infixo[], int *indice,int inicio, int fim){
    int i,pos;
    char raiz;
    if (inicio > fim) return;
    raiz = prefixo[*indice];
    (*indice)++;

    for (i=inicio;i<=fim;i++){
        if (infixo[i] == raiz){
            pos = i;
            break;
        }
    }

    posfixa(prefixo,infixo,indice,inicio,pos-1); //esquerda
    posfixa(prefixo,infixo,indice,pos+1,fim); //direita
    printf("%c", raiz); //raiz
}
int main(){
    char prefixo[27], infixo[27];
    int tam,indice;
    while (scanf("%26s %26s", &prefixo,&infixo) != EOF){
        indice = 0;
        tam = strlen(prefixo);
        posfixa(prefixo,infixo,&indice,0,tam-1);
        printf("\n");
    }
    return 0;
}
