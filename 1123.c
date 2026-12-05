/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Pedro Henrique Bonelli Silva
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1123
Data        : 04/12/2026
Observacao  : Data referente a ultima alteracao/passagem do codigo
Objetivo    : Encontrar o menor custo de pedagio ate o destino usando o algoritmo de Dijkstra.
Dificuldade : Modelar a restricao de nao poder sair da rota fixa apos entrar nela.
Uso de IA   : Usei para entender a restricao da rota e implementar o Dijkstra
-------------------------------------------------------------------------- */

#include <stdio.h>

#define INF 1000000000

int dijkstra(int n, int orig, int dest, int grafo[255][255]);

int main() {
    int n, m, c, k;

    while (scanf("%d %d %d %d", &n, &m, &c, &k) == 4 && (n || m || c || k)) {
        int grafo[255][255];

        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                grafo[i][j] = INF;
            }
        }

        for (int i = 0; i < m; i++) {
            int u, v, p;
            scanf("%d %d %d", &u, &v, &p);

            // Ao entrar na rota (0..c-1), so pode seguir o proximo trecho u -> u+1
            if (u < c && v < c) {
                if (v == u + 1 && p < grafo[u][v]) grafo[u][v] = p;
                if (u == v + 1 && p < grafo[v][u]) grafo[v][u] = p;
            } else if (u < c && v >= c) {
                if (p < grafo[v][u]) grafo[v][u] = p;
            } else if (v < c && u >= c) {
                if (p < grafo[u][v]) grafo[u][v] = p;
            } else {
                if (p < grafo[u][v]) grafo[u][v] = p;
                if (p < grafo[v][u]) grafo[v][u] = p;
            }
        }

        printf("%d\n", dijkstra(n, k, c - 1, grafo));
    }

    return 0;
}

int dijkstra(int n, int orig, int dest, int grafo[255][255]) {
    int dist[255];
    int vis[255] = {0};

    for (int i = 0; i < n; i++) {
        dist[i] = INF;
    }
    dist[orig] = 0;

    for (int cont = 0; cont < n; cont++) {
        int u = -1;
        for (int i = 0; i < n; i++) {
            if (!vis[i] && (u == -1 || dist[i] < dist[u])) {
                u = i;
            }
        }

        if (u == -1 || dist[u] == INF) {
            break;
        }
        vis[u] = 1;

        for (int v = 0; v < n; v++) {
            if (grafo[u][v] < INF && dist[u] + grafo[u][v] < dist[v]) {
                dist[v] = dist[u] + grafo[u][v];
            }
        }
    }

    return dist[dest];
}

