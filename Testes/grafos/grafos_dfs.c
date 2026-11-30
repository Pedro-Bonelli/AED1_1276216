
#include <stdio.h>

#define V 6

// Protótipo
void dfs(int grafo[V][V], int v, int visitado[]);

int main() {

    int grafo[V][V] = {
        {0, 1, 1, 0, 0, 0},
        {1, 0, 0, 1, 1, 0},
        {1, 0, 0, 1, 0, 0},
        {0, 1, 1, 0, 0, 1},
        {0, 1, 0, 0, 0, 1},
        {0, 0, 0, 1, 1, 0}
    };

    int visitado[V] = {0};

    int origem = 0;

    dfs(grafo, origem, visitado);

    printf("\n");

    return 0;
}

// Implementação da DFS
void dfs(int grafo[V][V], int v, int visitado[]) {
    visitado[v] = 1;

    printf("\t%d", v);

    for(int i = 0; i < V; i++){
        if(grafo[v][i] == 1 && !visitado[i]){
            dfs(grafo, i, visitado);
        }
    }

}
