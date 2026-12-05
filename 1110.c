/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Pedro Henrique Bonelli Silva
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1110
Data        : 01/12/2026
Observacao  : Data referente a ultima alteracao/passagem do codigo
Objetivo    : Simular o descarte de cartas e mostrar a carta restante usando lista encadeada.
Dificuldade : Acertar a formatacao da saida e a movimentacao de inicio/fim na lista.
Uso de IA   : Ajuda para adaptar a lista encadeada pro formato do beecrowd
-------------------------------------------------------------------------- */

#include <stdio.h>
#include <stdlib.h>

typedef struct cel {
    int carta;
    struct cel *seg;
} baralho;

void push(int carta_ins, baralho **inicio, baralho **fim);
int pop(baralho **inicio, baralho **fim);

int main() {
    int n;

    while (scanf("%d", &n) == 1 && n != 0) {
        baralho *inicio = NULL;
        baralho *fim = NULL;

        for (int i = 1; i <= n; i++) {
            push(i, &inicio, &fim);
        }

        printf("Discarded cards:");
        int tam = n;
        int prim = 1;

        while (tam > 1) {
            int desc = pop(&inicio, &fim);
            if (prim) {
                printf(" %d", desc);
                prim = 0;
            } else {
                printf(", %d", desc);
            }

            int aux = pop(&inicio, &fim);
            push(aux, &inicio, &fim);
            tam--;
        }

        printf("\n");
        int rest = pop(&inicio, &fim);
        printf("Remaining card: %d\n", rest);
    }

    return 0;
}

void push(int carta_ins, baralho **inicio, baralho **fim) {
    baralho *nova = malloc(sizeof(baralho));

    nova->carta = carta_ins;
    nova->seg = NULL;

    if (*inicio == NULL) {
        *inicio = nova;
        *fim = nova;
    } else {
        (*fim)->seg = nova;
        *fim = nova;
    }
}

int pop(baralho **inicio, baralho **fim) {
    baralho *remover = *inicio;
    int aux = remover->carta;

    *inicio = remover->seg;
    free(remover);

    if (*inicio == NULL) {
        *fim = NULL;
    }

    return aux;
}
