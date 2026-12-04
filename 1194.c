AED1_1277041
/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : <<<Nicolas Vendramin Gatti>>>
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1194
Data        : 03/12/2026
Objetivo    : Receber o percurso prefixo e infixo para retornar o percurso posfixo
Dificuldade : <<<Criar a funcao que transforma as informacoes recebidas em um percurso posfixo>>>
Uso de IA   : <<<Usei a IA para me auxiliar a criar a funcao, principalmente a entender como podia fazer aquilo>>>
-------------------------------------------------------------------------- */
#include <stdio.h>
#include <stdlib.h>

void transformar(char prefixo[], char infixo[], int inicio, int fim, int *indice){
    char raiz;
    int i,pos;
    if (inicio > fim) return;
    raiz = prefixo[*indice];
    (*indice)++;

    for (i=inicio;i<=fim;i++){
        if (infixo[i] == raiz){
            pos = i;
            break;
        }
    }

    transformar(prefixo,infixo,inicio,pos-1,indice);
    transformar(prefixo,infixo,pos+1,fim,indice);
    printf("%c", raiz);
}

int main(){
    int c,n;
    int indice;
    char prefixo[53], infixo[53];

    scanf("%d", &c);
    while (c!=0){
        scanf("%d %s %s", &n,&prefixo,&infixo);
        indice = 0;
        transformar(prefixo,infixo,0,n-1,&indice);
        printf("\n");
        c--;
    }
    return 0;
}
