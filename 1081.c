/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Pedro Henrique Bonelli Silva
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1081
Data        : 05/12/2026
Observacao  : Data referente a ultima alteracao/passagem do codigo
Objetivo    : Imprimir a arvore de busca em profundidade com indentacao por nivel.
Dificuldade : Acertar os espacos de indentacao e quebras de linha entre componentes.
Uso de IA   : Usei para entender a formatacao dos espacos na recursao e implementar
-------------------------------------------------------------------------- */

#include <stdio.h>

int dfs(int u, int v, int prof, int adj[25][25], int vis[25]);

int main() {
    int n, v, e, orig, dest;
    scanf("%d", &n);

    for (int caso = 1; caso <= n; caso++) {
        scanf("%d %d", &v, &e);

        int adj[25][25] = {{0}};
        int vis[25] = {0};

        for (int i = 0; i < e; i++) {
            scanf("%d %d", &orig, &dest);
            adj[orig][dest] = 1;
        }

        printf("Caso %d:\n", caso);
        for (int i = 0; i < v; i++) {
            if (!vis[i]) {
                if (dfs(i, v, 2, adj, vis)) {
                    printf("\n");
                }
            }
        }
    }

    return 0;
}

int dfs(int u, int v, int prof, int adj[25][25], int vis[25]) {
    int tem_aresta = 0;
    vis[u] = 1;

    for (int i = 0; i < v; i++) {
        if (adj[u][i]) {
            tem_aresta = 1;
            for (int s = 0; s < prof; s++) {
                printf(" ");
            }
            if (!vis[i]) {
                printf("%d-%d pathR(G,%d)\n", u, i, i);
                dfs(i, v, prof + 2, adj, vis);
            } else {
                printf("%d-%d\n", u, i);
            }
        }
    }

    return tem_aresta;
}

