/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Pedro Henrique Bonelli Silva
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1195
Data        : 03/12/2026
Observacao  : Data referente a ultima alteracao/passagem do codigo
Objetivo    : Montar uma arvore binaria de busca e imprimir os tres percursos.
Dificuldade : Evitar espacos extras na formatacao de saida dos percursos.
Uso de IA   : Usei para ajudar a montar os percursos na arvore e formatar a saida
-------------------------------------------------------------------------- */

#include <stdio.h>
#include <stdlib.h>

typedef struct cel {
    int valor;
    struct cel *esq;
    struct cel *dir;
} celula;

typedef celula* arvore;

arvore inserir(arvore r, int x);
void pre_ordem(arvore r);
void em_ordem(arvore r);
void pos_ordem(arvore r);
void liberar(arvore r);

int main() {
    int c, n, x;
    scanf("%d", &c);

    for (int caso = 1; caso <= c; caso++) {
        scanf("%d", &n);

        arvore r = NULL;
        for (int i = 0; i < n; i++) {
            scanf("%d", &x);
            r = inserir(r, x);
        }

        printf("Case %d:\n", caso);
        printf("Pre.:");
        pre_ordem(r);
        printf("\n");

        printf("In..:");
        em_ordem(r);
        printf("\n");

        printf("Post.:");
        pos_ordem(r);
        printf("\n\n");

        liberar(r);
    }

    return 0;
}

arvore inserir(arvore r, int x) {
    if (r == NULL) {
        r = malloc(sizeof(celula));
        r->valor = x;
        r->esq = NULL;
        r->dir = NULL;
    } else if (x < r->valor) {
        r->esq = inserir(r->esq, x);
    } else if (x > r->valor) {
        r->dir = inserir(r->dir, x);
    }
    return r;
}

void pre_ordem(arvore r) {
    if (r != NULL) {
        printf(" %d", r->valor);
        pre_ordem(r->esq);
        pre_ordem(r->dir);
    }
}

void em_ordem(arvore r) {
    if (r != NULL) {
        em_ordem(r->esq);
        printf(" %d", r->valor);
        em_ordem(r->dir);
    }
}

void pos_ordem(arvore r) {
    if (r != NULL) {
        pos_ordem(r->esq);
        pos_ordem(r->dir);
        printf(" %d", r->valor);
    }
}

void liberar(arvore r) {
    if (r != NULL) {
        liberar(r->esq);
        liberar(r->dir);
        free(r);
    }
}

