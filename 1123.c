AED1_1277041
/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : <<<Nicolas Vendramin Gatti>>>
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1123
Data        : 08/12/2026
Objetivo    : Encontrar o caminho de menor custo de uma cidade a outra, porem se entrar em uma das cidades que fazem parte de rota de servico, e necessario seguir ela ate o final.
Dificuldade : <<<Adaptar o codigo dijkstra para as condicoes dadas>>>
Uso de IA   : <<<Usei a IA para me ajudar a entender o exercicio e como implementar as condicoes>>>
-------------------------------------------------------------------------- */

#include <stdio.h>
#include <stdlib.h>

#define MAX 250
#define INF 1000000000

void inserirgrafo(int grafo[MAX][MAX], int u, int v, int p, int c) {

    // Ambas fora da rota
    if (u >= c && v >= c) {
        grafo[u][v] = p;
        grafo[v][u] = p;
    }

    // U fora e V dentro da rota
    else if (u >= c && v < c) {
        grafo[u][v] = p;
    }

    // V fora e U dentro da rota
    else if (u < c && v >= c) {
        grafo[v][u] = p;
    }

    // Ambas dentro da rota
    else {
        if (v == u + 1)
            grafo[u][v] = p;

        else if (u == v + 1)
            grafo[v][u] = p;
    }
}


int dijkstra(int grafo[MAX][MAX], int n, int origem, int destino) {

    int visitado[MAX] = {0};
    int distancia[MAX];
    int i, j, u, menor;

    // Inicializar as distancias
    for (i = 0; i < n; i++) {
        distancia[i] = INF;
    }

    distancia[origem] = 0;

    for (i = 0; i < n; i++) {

        menor = INF;
        u = -1;

        // Procurar o vertice de menor distancia
        for (j = 0; j < n; j++) {
            if (visitado[j] == 0 && distancia[j] < menor) {
                menor = distancia[j];
                u = j;
            }
        }

        if (u == -1)
            break;

        visitado[u] = 1;

        // Se chegou ao destino, pode parar
        if (u == destino)
            break;

        // Atualizar as distancias dos vizinhos
        for (j = 0; j < n; j++) {
            if (grafo[u][j] != -1 && visitado[j] == 0) {

                if (distancia[u] + grafo[u][j] < distancia[j]) {
                    distancia[j] = distancia[u] + grafo[u][j];
                }
            }
        }
    }

    return distancia[destino];
}


int main() {

    int n, m, c, k;
    int u, v, p;
    int i, j;
    int grafo[MAX][MAX];

    while (scanf("%d %d %d %d", &n, &m, &c, &k) == 4) {

        if (n == 0 && m == 0 && c == 0 && k == 0)
            break;

        // Inicializar a matriz de adjacencia
        for (i = 0; i < n; i++) {
            for (j = 0; j < n; j++) {
                grafo[i][j] = -1;
            }
        }

        // Inserir as estradas
        for (i = 0; i < m; i++) {
            scanf("%d %d %d", &u, &v, &p);

            inserirgrafo(grafo, u, v, p, c);
        }

        printf("%d\n", dijkstra(grafo, n, k, c - 1));
    }

    return 0;
}
