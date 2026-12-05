/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Pedro Henrique Bonelli Silva
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1256
Data        : 05/12/2026
Observacao  : Data referente a ultima alteracao/passagem do codigo
Objetivo    : Implementar uma tabela hash com tratamento de colisoes por encadeamento.
Dificuldade : Manter a ordem de insercao nas listas e evitar linha em branco extra no fim.
Uso de IA   : Para ajudar a montar a tabela hash com listas e acertar os espacos
-------------------------------------------------------------------------- */

#include <stdio.h>
#include <stdlib.h>

typedef struct cel {
    int valor;
    struct cel *seg;
} no;

void inserir(int x, no **inicio, no **fim);
void liberar(no *inicio);

int main() {
    int n, m, c, x;
    scanf("%d", &n);

    for (int caso = 0; caso < n; caso++) {
        if (caso > 0) {
            printf("\n");
        }

        scanf("%d %d", &m, &c);

        no **inicio = calloc(m, sizeof(no *));
        no **fim = calloc(m, sizeof(no *));

        for (int i = 0; i < c; i++) {
            scanf("%d", &x);
            int idx = x % m;
            inserir(x, &inicio[idx], &fim[idx]);
        }

        for (int i = 0; i < m; i++) {
            printf("%d -> ", i);
            no *atual = inicio[i];
            while (atual != NULL) {
                printf("%d -> ", atual->valor);
                atual = atual->seg;
            }
            printf("\\\n");
            liberar(inicio[i]);
        }

        free(inicio);
        free(fim);
    }

    return 0;
}

void inserir(int x, no **inicio, no **fim) {
    no *novo = malloc(sizeof(no));
    novo->valor = x;
    novo->seg = NULL;

    if (*inicio == NULL) {
        *inicio = novo;
        *fim = novo;
    } else {
        (*fim)->seg = novo;
        *fim = novo;
    }
}

void liberar(no *inicio) {
    no *aux;
    while (inicio != NULL) {
        aux = inicio;
        inicio = inicio->seg;
        free(aux);
    }
}

