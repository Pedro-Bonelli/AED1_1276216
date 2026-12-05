/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Pedro Henrique Bonelli Silva
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1062
Data        : 02/12/2026
Observacao  : Data referente a ultima alteracao/passagem do codigo
Objetivo    : Verificar se a permutacao de vagoes pode ser obtida usando uma pilha.
Dificuldade : Controlar os blocos de entrada terminados em zero e simular a estacao.
Uso de IA   : Para entender melhor a simulacao com pilha e montar o codigo
-------------------------------------------------------------------------- */

#include <stdio.h>
#include <stdlib.h>

typedef struct cel {
    int num;
    struct cel *seg;
} pilha;

void push(int x, pilha **topo);
void pop(pilha **topo);
void liberar(pilha *topo);

int main() {
    int n;

    while (scanf("%d", &n) == 1 && n != 0) {
        int *v = malloc(n * sizeof(int));

        while (scanf("%d", &v[0]) == 1 && v[0] != 0) {
            for (int i = 1; i < n; i++) {
                scanf("%d", &v[i]);
            }

            pilha *topo = NULL;
            int idx = 0;

            for (int i = 1; i <= n; i++) {
                push(i, &topo);
                while (topo != NULL && topo->num == v[idx]) {
                    pop(&topo);
                    idx++;
                }
            }

            if (topo == NULL) {
                printf("Yes\n");
            } else {
                printf("No\n");
                liberar(topo);
            }
        }

        printf("\n");
        free(v);
    }

    return 0;
}

void push(int x, pilha **topo) {
    pilha *novo = malloc(sizeof(pilha));
    novo->num = x;
    novo->seg = *topo;
    *topo = novo;
}

void pop(pilha **topo) {
    if (*topo == NULL) {
        return;
    }
    pilha *rem = *topo;
    *topo = rem->seg;
    free(rem);
}

void liberar(pilha *topo) {
    pilha *aux;
    while (topo != NULL) {
        aux = topo;
        topo = topo->seg;
        free(aux);
    }
}

