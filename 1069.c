/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Pedro Henrique Bonelli Silva
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1069
Data        : 02/12/2026
Observacao  : Data referente a ultima alteracao/passagem do codigo
Objetivo    : Contar quantos diamantes podem ser formados em cada expressao usando pilha.
Dificuldade : Ignorar a areia e contabilizar cada par de diamante ao desempilhar.
Uso de IA   : Para ajudar a montar a pilha e contar os pares certinho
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
    int n;
    char exp[1005];

    if (scanf("%d", &n) != 1) return 0;

    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF);

    for (int i = 0; i < n; i++) {
        if (fgets(exp, sizeof(exp), stdin) == NULL) break;

        pilha *topo = NULL;
        int cont = 0;

        for (int j = 0; exp[j] != '\0'; j++) {
            if (exp[j] == '<') {
                push('<', &topo);
            } else if (exp[j] == '>') {
                if (pop(&topo)) {
                    cont++;
                }
            }
        }

        printf("%d\n", cont);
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

