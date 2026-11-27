AED1_1277041
/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : <<<Nicolas Vendramin Gatti>>>
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1195
Data        : 18/11/2026
Objetivo    : Construir uma arvore binaria de busca e imprimir de maneira infixa,posfixa e prefixa.
Dificuldade : <<<Conseguir imprimir da forma que o beecrowd desejava>>>
Uso de IA   : <<<Usei a IA para me auxiliar na parte de impressao do codigo na form que o beecrowd desejava>>>
-------------------------------------------------------------------------- */

#include <stdio.h>
#include <stdlib.h>

struct cel{
    int conteudo;
    struct cel *esq;
    struct cel *dir;
};

typedef struct cel no;
typedef no *arvore;

void infixa(arvore r, int *primeiro){
    if (r != NULL){
        infixa(r->esq, primeiro);

        if (*primeiro == 0)
            printf(" ");

        printf("%d", r->conteudo);
        *primeiro = 0;

        infixa(r->dir, primeiro);
    }
}
void prefixa(arvore r, int *primeiro){
    if (r != NULL){
        if (*primeiro == 0)
            printf(" ");

        printf("%d", r->conteudo);
        *primeiro = 0;

        prefixa(r->esq, primeiro);
        prefixa(r->dir, primeiro);
    }
}
void posfixa(arvore r, int *primeiro){
    if (r != NULL){
        posfixa(r->esq, primeiro);
        posfixa(r->dir, primeiro);

        if (*primeiro == 0)
            printf(" ");

        printf("%d", r->conteudo);
        *primeiro = 0;
    }
}

arvore insere(arvore r, int x){
    no *novo,*f,*p;

    novo = malloc(sizeof(no));
    novo->conteudo = x;
    novo->esq = NULL;
    novo->dir = NULL;
    if (r==NULL) return novo;
    f = r;
    while (f!=NULL){
        p = f;
        if (f->conteudo > x) f = f->esq;
        else f = f->dir;
    }

    if (p->conteudo > novo->conteudo) p->esq = novo;
    else p->dir = novo;

    return r;
}

void limpar(arvore r){
    if (r!=NULL){
        limpar(r->esq);
        limpar(r->dir);
        free(r);
    }
}

int main(){
    int c,n,i,s=1,primeiro=1;
    int *v;
    arvore r = NULL;
    scanf("%d", &c);
    while (c!=0){
        scanf("%d", &n);
        v = malloc(n*sizeof(int));
        for (i=0;i<n;i++){
            scanf("%d", &v[i]);
            r = insere(r,v[i]);
        }
        printf("Case %d:\n", s);
        int primeiro = 1;

        printf("Pre.: ");
        prefixa(r, &primeiro);

        primeiro = 1;

        printf("\nIn..: ");
        infixa(r, &primeiro);

        primeiro = 1;

        printf("\nPost: ");
        posfixa(r, &primeiro);

        printf("\n\n");
        limpar(r);
        free(v);
        r = NULL;
        s++;
        c--;
    }
}
