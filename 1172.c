AED1_1277041
/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : <<<Nicolas Vendramin Gatti>>>
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1172
Data        : 06/12/2026
Objetivo    : Ler um vetor e substituir os valores nulos ou negativos por 1
Dificuldade : <<<Lembrar como manipular um vetor sem os colchetes>>>
Uso de IA   : <<<Usei a IA pra me lembrar como manipulava um vetor sem usar os colchetes>>>
-------------------------------------------------------------------------- */

#include <stdio.h>

int main(){
    int *v;
    int i;
    v = malloc(10*sizeof(int));
    for (i=0;i<10;i++){
        scanf("%d", v+i);
    }
    for (i=0;i<10;i++){
        if (*(v+i) <= 0) *(v+i) = 1;
    }
    for (i=0;i<10;i++){
        printf("X[%d] = %d\n",i, *(v+i));
    }
    return 0;
}
