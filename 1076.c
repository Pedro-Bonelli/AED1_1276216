/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Pedro Henrique Bonelli Silva
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1076
Data        : 04/12/2026
Observacao  : Data referente a ultima alteracao/passagem do codigo
Objetivo    : Calcular o minimo de movimentos para desenhar um labirinto usando DFS.
Dificuldade : Evitar contar arestas repetidas na entrada usando matriz de adjacencia.
Uso de IA   : Para entender como evitar arestas repetidas e montar a busca
-------------------------------------------------------------------------- */

#include <stdio.h>

void dfs(int u, int v, int adj[55][55], int vis[55], int *passos);

int main() {
    int t, ini, v, a, x, y;
    scanf("%d", &t);

    for (int caso = 0; caso < t; caso++) {
        scanf("%d", &ini);
        scanf("%d %d", &v, &a);

        int adj[55][55] = {{0}};
        int vis[55] = {0};

        for (int i = 0; i < a; i++) {
            scanf("%d %d", &x, &y);
            adj[x][y] = 1;
            adj[y][x] = 1;
        }

        int passos = 0;
        dfs(ini, v, adj, vis, &passos);

        printf("%d\n", passos * 2);
    }

    return 0;
}

void dfs(int u, int v, int adj[55][55], int vis[55], int *passos) {
    vis[u] = 1;

    for (int i = 0; i < v; i++) {
        if (adj[u][i] && !vis[i]) {
            (*passos)++;
            dfs(i, v, adj, vis, passos);
        }
    }
}

