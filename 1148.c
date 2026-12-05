/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Pedro Henrique Bonelli Silva
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1148
Data        : 05/12/2026
Observacao  : Data referente a ultima alteracao/passagem do codigo
Objetivo    : Calcular o menor tempo de envio de cartas considerando cidades do mesmo pais.
Dificuldade : Identificar componentes fortemente conexos para zerar custos internos e aplicar Dijkstra.
Uso de IA   : Ajuda para entender a parte dos grupos de cidades e montar o codigo
-------------------------------------------------------------------------- */

#include <stdio.h>

#define INF 1000000000
#define MAXN 505

int grafo[MAXN][MAXN];
int disc[MAXN], low[MAXN], na_pilha[MAXN], pilha[MAXN], scc[MAXN];
int tempo_dfs, topo_pilha, qtd_scc;

void tarjan(int u, int n);
int dijkstra(int n, int orig, int dest);

int main() {
    int n, e, k;

    while (scanf("%d %d", &n, &e) == 2 && (n || e)) {
        for (int i = 1; i <= n; i++) {
            disc[i] = 0;
            low[i] = 0;
            na_pilha[i] = 0;
            scc[i] = 0;
            for (int j = 1; j <= n; j++) {
                grafo[i][j] = (i == j) ? 0 : INF;
            }
        }

        for (int i = 0; i < e; i++) {
            int x, y, h;
            scanf("%d %d %d", &x, &y, &h);
            if (h < grafo[x][y]) {
                grafo[x][y] = h;
            }
        }

        tempo_dfs = 0;
        topo_pilha = 0;
        qtd_scc = 0;

        for (int i = 1; i <= n; i++) {
            if (disc[i] == 0) {
                tarjan(i, n);
            }
        }

        // Cidades no mesmo componente fortemente conexo pertencem ao mesmo pais
        for (int i = 1; i <= n; i++) {
            for (int j = 1; j <= n; j++) {
                if (scc[i] == scc[j]) {
                    grafo[i][j] = 0;
                }
            }
        }

        scanf("%d", &k);
        for (int i = 0; i < k; i++) {
            int orig, dest;
            scanf("%d %d", &orig, &dest);

            int resp = dijkstra(n, orig, dest);
            if (resp >= INF) {
                printf("Nao e possivel entregar a carta\n");
            } else {
                printf("%d\n", resp);
            }
        }
        printf("\n");
    }

    return 0;
}

void tarjan(int u, int n) {
    disc[u] = low[u] = ++tempo_dfs;
    pilha[topo_pilha++] = u;
    na_pilha[u] = 1;

    for (int v = 1; v <= n; v++) {
        if (u != v && grafo[u][v] < INF) {
            if (disc[v] == 0) {
                tarjan(v, n);
                if (low[v] < low[u]) low[u] = low[v];
            } else if (na_pilha[v]) {
                if (disc[v] < low[u]) low[u] = disc[v];
            }
        }
    }

    if (low[u] == disc[u]) {
        qtd_scc++;
        while (1) {
            int w = pilha[--topo_pilha];
            na_pilha[w] = 0;
            scc[w] = qtd_scc;
            if (w == u) break;
        }
    }
}

int dijkstra(int n, int orig, int dest) {
    int dist[MAXN];
    int vis[MAXN] = {0};

    for (int i = 1; i <= n; i++) {
        dist[i] = INF;
    }
    dist[orig] = 0;

    for (int cont = 0; cont < n; cont++) {
        int u = -1;
        for (int i = 1; i <= n; i++) {
            if (!vis[i] && (u == -1 || dist[i] < dist[u])) {
                u = i;
            }
        }

        if (u == -1 || dist[u] == INF) break;
        if (u == dest) return dist[dest];
        vis[u] = 1;

        for (int v = 1; v <= n; v++) {
            if (grafo[u][v] < INF && dist[u] + grafo[u][v] < dist[v]) {
                dist[v] = dist[u] + grafo[u][v];
            }
        }
    }

    return dist[dest];
}

