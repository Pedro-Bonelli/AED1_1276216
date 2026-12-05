/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Pedro Henrique Bonelli Silva
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1610
Data        : 04/12/2026
Observacao  : Data referente a ultima alteracao/passagem do codigo
Objetivo    : Verificar se ha ciclo (dependencia circular) em um grafo direcionado.
Dificuldade : Detectar ciclos em grafos grandes sem estourar a pilha de recursao.
Uso de IA   : Para corrigir o ponteiro na lista e ajustar a busca sem estourar a pilha
-------------------------------------------------------------------------- */

#include <stdio.h>
#include <stdlib.h>

typedef struct cel {
    int destino;
    struct cel *seg;
} aresta;

void push(int destino_cad, aresta **cabeca);
int tem_ciclo(int inicio, aresta **grafo, aresta **prox_aresta, int *visitado, int *pilha);
void liberar(aresta *cabeca);

int main() {
    int t, n, m;
    int a, b;

    scanf("%d", &t);

    for (int caso = 0; caso < t; caso++) {
        scanf("%d %d", &n, &m);

        aresta **grafo = calloc(n + 1, sizeof(aresta *));
        aresta **prox_aresta = malloc((n + 1) * sizeof(aresta *));
        int *visitado = calloc(n + 1, sizeof(int));
        int *pilha = malloc((n + 1) * sizeof(int));

        for (int i = 0; i < m; i++) {
            scanf("%d %d", &a, &b);
            push(b, &grafo[a]);
        }

        for (int i = 1; i <= n; i++) {
            prox_aresta[i] = grafo[i];
        }

        int ciclo = 0;
        for (int i = 1; i <= n; i++) {
            if (visitado[i] == 0) {
                if (tem_ciclo(i, grafo, prox_aresta, visitado, pilha) == 1) {
                    ciclo = 1;
                    break;
                }
            }
        }

        if (ciclo == 1) {
            printf("SIM\n");
        } else {
            printf("NAO\n");
        }

        for (int i = 1; i <= n; i++) {
            liberar(grafo[i]);
        }
        free(grafo);
        free(prox_aresta);
        free(visitado);
        free(pilha);
    }

    return 0;
}

void push(int destino_cad, aresta **cabeca) {
    aresta *nova = malloc(sizeof(aresta));
    nova->destino = destino_cad;
    nova->seg = *cabeca;
    *cabeca = nova;
}

int tem_ciclo(int inicio, aresta **grafo, aresta **prox_aresta, int *visitado, int *pilha) {
    int topo = 0;
    (void)grafo;

    visitado[inicio] = 1; // em processamento na cadeia atual
    pilha[topo++] = inicio;

    while (topo > 0) {
        int atual = pilha[topo - 1];

        if (prox_aresta[atual] != NULL) {
            int prox = prox_aresta[atual]->destino;
            prox_aresta[atual] = prox_aresta[atual]->seg;

            if (visitado[prox] == 1) {
                return 1;
            }
            if (visitado[prox] == 0) {
                visitado[prox] = 1;
                pilha[topo++] = prox;
            }
        } else {
            visitado[atual] = 2; // subgrafo ja fechado sem ciclos
            topo--;
        }
    }

    return 0;
}

void liberar(aresta *cabeca) {
    aresta *aux;

    while (cabeca != NULL) {
        aux = cabeca;
        cabeca = cabeca->seg;
        free(aux);
    }
}
