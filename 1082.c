/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Pedro Henrique Bonelli Silva
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1082
Data        : 04/12/2026
Observacao  : Data referente a ultima alteracao/passagem do codigo
Objetivo    : Encontrar e listar os componentes conexos de um grafo em ordem alfabetica.
Dificuldade : Garantir a ordenacao dos vertices dentro de cada componente.
Uso de IA   : Usei para entender o problema e implementar a busca dos componentes
-------------------------------------------------------------------------- */

#include <stdio.h>

void dfs(int u, int v, int adj[26][26], int vis[26], int comp[26]);

int main() {
    int n, v, e;
    char a, b;

    scanf("%d", &n);

    for (int caso = 1; caso <= n; caso++) {
        scanf("%d %d", &v, &e);

        int adj[26][26] = {{0}};
        int vis[26] = {0};

        for (int i = 0; i < e; i++) {
            scanf(" %c %c", &a, &b);
            adj[a - 'a'][b - 'a'] = 1;
            adj[b - 'a'][a - 'a'] = 1;
        }

        printf("Case #%d:\n", caso);
        int qtd = 0;

        for (int i = 0; i < v; i++) {
            if (!vis[i]) {
                int comp[26] = {0};
                dfs(i, v, adj, vis, comp);

                for (int j = 0; j < v; j++) {
                    if (comp[j]) {
                        printf("%c,", 'a' + j);
                    }
                }
                printf("\n");
                qtd++;
            }
        }

        printf("%d connected components\n\n", qtd);
    }

    return 0;
}

void dfs(int u, int v, int adj[26][26], int vis[26], int comp[26]) {
    vis[u] = 1;
    comp[u] = 1;

    for (int i = 0; i < v; i++) {
        if (adj[u][i] && !vis[i]) {
            dfs(i, v, adj, vis, comp);
        }
    }
}

