/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Pedro Henrique Bonelli Silva
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1466
Data        : 03/12/2026
Observacao  : Data referente a ultima alteracao/passagem do codigo
Objetivo    : Percorrer uma arvore binaria de busca por nivel usando fila.
Dificuldade : Combinar a insercao na ABP com a fila encadeada para busca em largura.
Uso de IA   : Ajuda para juntar a arvore com a fila e implementar a busca por nivel
-------------------------------------------------------------------------- */

#include <stdio.h>
#include <stdlib.h>

typedef struct cel {
    int valor;
    struct cel *esq;
    struct cel *dir;
} celula;

typedef celula* arvore;

typedef struct no_fila {
    arvore no;
    struct no_fila *seg;
} fila;

arvore inserir(arvore r, int x);
void enfileirar(arvore no, fila **inicio, fila **fim);
arvore desenfileirar(fila **inicio, fila **fim);
void bfs(arvore r);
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
        bfs(r);
        printf("\n");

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

void enfileirar(arvore no, fila **inicio, fila **fim) {
    fila *novo = malloc(sizeof(fila));
    novo->no = no;
    novo->seg = NULL;

    if (*inicio == NULL) {
        *inicio = novo;
        *fim = novo;
    } else {
        (*fim)->seg = novo;
        *fim = novo;
    }
}

arvore desenfileirar(fila **inicio, fila **fim) {
    fila *rem = *inicio;
    arvore no = rem->no;
    *inicio = rem->seg;
    free(rem);

    if (*inicio == NULL) {
        *fim = NULL;
    }
    return no;
}

void bfs(arvore r) {
    if (r == NULL) return;

    fila *inicio = NULL;
    fila *fim = NULL;
    int prim = 1;

    enfileirar(r, &inicio, &fim);

    while (inicio != NULL) {
        arvore atual = desenfileirar(&inicio, &fim);

        if (!prim) printf(" ");
        printf("%d", atual->valor);
        prim = 0;

        if (atual->esq != NULL) enfileirar(atual->esq, &inicio, &fim);
        if (atual->dir != NULL) enfileirar(atual->dir, &inicio, &fim);
    }
    printf("\n");
}

void liberar(arvore r) {
    if (r != NULL) {
        liberar(r->esq);
        liberar(r->dir);
        free(r);
    }
}

