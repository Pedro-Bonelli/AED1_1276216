/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Pedro Henrique Bonelli Silva
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1068
Data        : 01/12/2026
Observacao  : Data referente a ultima alteracao/passagem do codigo
Objetivo    : Verificar se os parenteses de uma expressao estao balanceados.
Dificuldade : Tratar fechamento de parenteses com a pilha vazia.
Uso de IA   : Usei para passar a verificacao pra pilha e corrigir o cabecalho
-------------------------------------------------------------------------- */

#include <stdio.h>
#include <stdlib.h>

typedef struct cel {
    char c;
    struct cel *seg;
} pilha;

void push(char c, pilha **topo);
int pop(pilha **topo);
void liberar(pilha *topo);

int main() {
    char exp[1005];

    while (scanf("%s", exp) != EOF) {
        pilha *topo = NULL;
        int erro = 0;

        for (int i = 0; exp[i] != '\0'; i++) {
            if (exp[i] == '(') {
                push('(', &topo);
            } else if (exp[i] == ')') {
                if (!pop(&topo)) {
                    erro = 1;
                    break;
                }
            }
        }

        if (erro == 0 && topo == NULL) {
            printf("correct\n");
        } else {
            printf("incorrect\n");
        }

        liberar(topo);
    }

    return 0;
}

void push(char c, pilha **topo) {
    pilha *novo = malloc(sizeof(pilha));
    novo->c = c;
    novo->seg = *topo;
    *topo = novo;
}

int pop(pilha **topo) {
    if (*topo == NULL) {
        return 0;
    }

    pilha *rem = *topo;
    *topo = rem->seg;
    free(rem);
    return 1;
}

void liberar(pilha *topo) {
    pilha *aux;
    while (topo != NULL) {
        aux = topo;
        topo = topo->seg;
        free(aux);
    }
}
