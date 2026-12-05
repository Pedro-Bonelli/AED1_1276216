/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Pedro Henrique Bonelli Silva
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1077
Data        : 02/12/2026
Observacao  : Data referente a ultima alteracao/passagem do codigo
Objetivo    : Converter expressoes aritmeticas da notacao infixa para posfixa usando pilha.
Dificuldade : Tratar precedencia de operadores e associatividade a direita do '^'.
Uso de IA   : Ajuda para revisar a precedencia dos operadores e implementar com pilha
-------------------------------------------------------------------------- */

#include <stdio.h>
#include <stdlib.h>

typedef struct cel {
    char op;
    struct cel *seg;
} pilha;

void push(char op, pilha **topo);
char pop(pilha **topo);
int prio(char op);
int eh_operando(char c);

int main() {
    int n;
    char exp[1005];

    scanf("%d", &n);

    for (int i = 0; i < n; i++) {
        scanf("%s", exp);

        pilha *topo = NULL;

        for (int j = 0; exp[j] != '\0'; j++) {
            char c = exp[j];

            if (eh_operando(c)) {
                printf("%c", c);
            } else if (c == '(') {
                push(c, &topo);
            } else if (c == ')') {
                while (topo != NULL && topo->op != '(') {
                    printf("%c", pop(&topo));
                }
                if (topo != NULL) {
                    pop(&topo);
                }
            } else {
                // '^' associa da direita para a esquerda, os demais da esquerda para a direita
                while (topo != NULL && topo->op != '(' &&
                       (prio(topo->op) > prio(c) || (prio(topo->op) == prio(c) && c != '^'))) {
                    printf("%c", pop(&topo));
                }
                push(c, &topo);
            }
        }

        while (topo != NULL) {
            printf("%c", pop(&topo));
        }
        printf("\n");
    }

    return 0;
}

void push(char op, pilha **topo) {
    pilha *novo = malloc(sizeof(pilha));
    novo->op = op;
    novo->seg = *topo;
    *topo = novo;
}

char pop(pilha **topo) {
    pilha *rem = *topo;
    char c = rem->op;
    *topo = rem->seg;
    free(rem);
    return c;
}

int prio(char op) {
    if (op == '^') return 3;
    if (op == '*' || op == '/') return 2;
    if (op == '+' || op == '-') return 1;
    return 0;
}

int eh_operando(char c) {
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9');
}

