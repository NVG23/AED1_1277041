AED1_1277041
/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : <<<Nicolas Vendramin Gatti>>>
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1201
Data        : 05/12/2026
Objetivo    : Realizar as funcoes pedidas pelo usuario em relacao a uma arvore binaria de busca
Dificuldade : <<<Criar corretamente a funcao remover e deixar na formatacao de saida do beecrowd>>>
Uso de IA   : <<<Usei a IA para me auxiliar na criacao da funcao de remover e para deixar na formatacao de saida exigida pelo beecrowd>>>
-------------------------------------------------------------------------- */

// SEM A FORMATACAO DE SAIDA:
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

struct cel{
    int conteudo;
    struct cel *esq;
    struct cel *dir;
};

typedef struct cel no;
typedef no *arvore;

void infixa(arvore r){
    if (r!=NULL){
        infixa(r->esq);
        printf("%d ", r->conteudo);
        infixa(r->dir);
    }
}

void prefixa(arvore r){
    if (r!=NULL){
        printf("%d ", r->conteudo);
        prefixa(r->esq);
        prefixa(r->dir);
    }
}

void posfixa(arvore r){
    if (r!=NULL){
        posfixa(r->esq);
        posfixa(r->dir);
        printf("%d ", r->conteudo);
    }
}

arvore inserirarv(arvore r, int x){
    no *novo;
    no *f,*p;
    novo = malloc(sizeof(no));
    novo->esq = NULL;
    novo->dir = NULL;
    novo->conteudo = x;
    if (r == NULL) return novo;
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

int buscararv(arvore r, int x){
    no *f;
    f = r;
    while (f!=NULL && f->conteudo != x){
        if (f->conteudo > x) f=f->esq;
        else f=f->dir;
    }

    if (f==NULL) return 0;
    if (f->conteudo == x) return 1;
}

arvore removerarv(arvore r, int x){
    no *lixo;
    no *p,*f;
    no *pai,*filho;
    p = NULL;
    f = r;

    //Percorrer ate o elemento
    while (f!=NULL && f->conteudo != x){
        p = f;
        if (f->conteudo > x) f=f->esq;
        else f=f->dir;
    }

    // Nao tem o numero
    if (f == NULL) return r;


    if (f->conteudo == x){
        //Tem o numero e nao tem filho
        if (f->esq == NULL && f->dir == NULL){
            if (p==NULL){ //Se for a raiz
                r = NULL;
            }
            else if(p->conteudo > x) {
                p->esq = NULL;
            }
            else p->dir = NULL;
            free(f);
            return r;
        }

        // Tem o numero e tem 1 filho
        //filho da direita
        if (f->dir != NULL && f->esq == NULL){
            if (p==NULL) r = f->dir;
            else if (p->conteudo > x){
                p->esq = f->dir;
            }
            else p->dir = f->dir;
            free(f);
            return r;
        }
        // filho da esquerda
        if (f->dir == NULL && f->esq != NULL){
            if (p==NULL) r = f->esq;
            else if (p->conteudo > x){
                p->esq = f->esq;
            }
            else p->dir = f->esq;
            free(f);
            return r;
        }

        // Tem o numero e tem 2 filhos (remover raiz da sub-arvore)
        pai = f;
        filho = f->esq; // Nesse caso f e a raiz da sub-arvore
        while (filho->dir != NULL){
            pai = filho;
            filho = filho->dir;
        }

        f->conteudo = filho->conteudo;

        if (pai == f) {
            f->esq = filho->esq;
        }
        else{
            pai->dir = filho->esq;
        }
        free(filho);
        return r;
    }
}

int main(){
    int x,vdd;
    char letra;
    char comando[20];
    arvore r;
    r = NULL;
    while (scanf("%19s", comando) != EOF){
        if (strcmp(comando,"I") == 0){
            scanf("%d", &x);
            r = inserirarv(r,x);
        }
        if (strcmp(comando,"P") == 0){
            scanf("%d", &x);
            vdd = buscararv(r,x);
            if (vdd == 1) printf("%d existe", x);
            if (vdd == 0) printf("%d nao existe", x);
        }
        if (strcmp(comando, "R") == 0){
            scanf("%d", &x);
            r = removerarv(r,x);
        }
        if (strcmp(comando, "INFIXA") == 0){
            infixa(r);
        }
        if (strcmp(comando, "POSFIXA") == 0){
            posfixa(r);
        }
        if (strcmp(comando, "PREFIXA") == 0){
            prefixa(r);
        }
        printf("\n");
    }

    return 0;
}

// COM A FORMATACAO DE SAIDA:
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

struct cel{
    int conteudo;
    struct cel *esq;
    struct cel *dir;
};

typedef struct cel no;
typedef no *arvore;

void infixa(arvore r, int *primeiro){
    if (r!=NULL){
        infixa(r->esq, primeiro);

        if (*primeiro == 0) printf(" ");
        printf("%d", r->conteudo);
        *primeiro = 0;

        infixa(r->dir, primeiro);
    }
}

void prefixa(arvore r, int *primeiro){
    if (r!=NULL){
        if (*primeiro == 0) printf(" ");
        printf("%d", r->conteudo);
        *primeiro = 0;

        prefixa(r->esq, primeiro);
        prefixa(r->dir, primeiro);
    }
}

void posfixa(arvore r, int *primeiro){
    if (r!=NULL){
        posfixa(r->esq, primeiro);
        posfixa(r->dir, primeiro);

        if (*primeiro == 0) printf(" ");
        printf("%d", r->conteudo);
        *primeiro = 0;
    }
}

arvore inserirarv(arvore r, int x){
    no *novo;
    no *f,*p;
    novo = malloc(sizeof(no));
    novo->esq = NULL;
    novo->dir = NULL;
    novo->conteudo = x;

    if (r == NULL) return novo;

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

int buscararv(arvore r, int x){
    no *f;
    f = r;

    while (f!=NULL && f->conteudo != x){
        if (f->conteudo > x) f=f->esq;
        else f=f->dir;
    }

    if (f==NULL) return 0;
    return 1;
}

arvore removerarv(arvore r, int x){
    no *lixo;
    no *p,*f;
    no *pai,*filho;

    p = NULL;
    f = r;

    // Percorrer ate o elemento
    while (f!=NULL && f->conteudo != x){
        p = f;
        if (f->conteudo > x) f=f->esq;
        else f=f->dir;
    }

    // Nao tem o numero
    if (f == NULL) return r;

    if (f->conteudo == x){

        // Tem o numero e nao tem filho
        if (f->esq == NULL && f->dir == NULL){
            if (p==NULL){
                r = NULL;
            }
            else if(p->conteudo > x){
                p->esq = NULL;
            }
            else p->dir = NULL;

            free(f);
            return r;
        }

        // Tem o numero e tem 1 filho
        // Filho da direita
        if (f->dir != NULL && f->esq == NULL){
            if (p==NULL) r = f->dir;
            else if (p->conteudo > x){
                p->esq = f->dir;
            }
            else p->dir = f->dir;

            free(f);
            return r;
        }

        // Filho da esquerda
        if (f->dir == NULL && f->esq != NULL){
            if (p==NULL) r = f->esq;
            else if (p->conteudo > x){
                p->esq = f->esq;
            }
            else p->dir = f->esq;

            free(f);
            return r;
        }

        // Tem o numero e tem 2 filhos
        pai = f;
        filho = f->esq;

        while (filho->dir != NULL){
            pai = filho;
            filho = filho->dir;
        }

        f->conteudo = filho->conteudo;

        if (pai == f){
            f->esq = filho->esq;
        }
        else{
            pai->dir = filho->esq;
        }

        free(filho);
        return r;
    }

    return r;
}

int main(){
    int x,vdd,primeiro;
    char comando[20];
    arvore r;

    r = NULL;

    while (scanf("%19s", comando) != EOF){

        if (strcmp(comando,"I") == 0){
            scanf("%d", &x);
            r = inserirarv(r,x);
        }

        if (strcmp(comando,"P") == 0){
            scanf("%d", &x);
            vdd = buscararv(r,x);

            if (vdd == 1) printf("%d existe\n", x);
            if (vdd == 0) printf("%d nao existe\n", x);
        }

        if (strcmp(comando,"R") == 0){
            scanf("%d", &x);
            r = removerarv(r,x);
        }

        if (strcmp(comando,"INFIXA") == 0){
            primeiro = 1;
            infixa(r, &primeiro);
            printf("\n");
        }

        if (strcmp(comando,"POSFIXA") == 0){
            primeiro = 1;
            posfixa(r, &primeiro);
            printf("\n");
        }

        if (strcmp(comando,"PREFIXA") == 0){
            primeiro = 1;
            prefixa(r, &primeiro);
            printf("\n");
        }
    }

    return 0;
}
