/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Pedro Henrique Bonelli Silva
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1201
Data        : 03/12/2026
Observacao  : Data referente a ultima alteracao/passagem do codigo
Objetivo    : Realizar insercao, busca, remocao e percursos em uma arvore binaria de busca.
Dificuldade : Tratar a remocao de no com dois filhos usando o antecessor da subarvore esquerda.
Uso de IA   : Para ajudar na implementacao da remocao na arvore e na formatacao
-------------------------------------------------------------------------- */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct cel {
    int valor;
    struct cel *esq;
    struct cel *dir;
} celula;

typedef celula* arvore;

arvore inserir(arvore r, int x);
arvore remover(arvore r, int x);
int buscar(arvore r, int x);
void infixa(arvore r, int *prim);
void prefixa(arvore r, int *prim);
void posfixa(arvore r, int *prim);
void liberar(arvore r);

int main() {
    arvore r = NULL;
    char op[15];
    int x, prim;

    while (scanf("%s", op) != EOF) {
        if (strcmp(op, "I") == 0) {
            scanf("%d", &x);
            r = inserir(r, x);
        } else if (strcmp(op, "R") == 0) {
            scanf("%d", &x);
            r = remover(r, x);
        } else if (strcmp(op, "P") == 0) {
            scanf("%d", &x);
            if (buscar(r, x)) {
                printf("%d existe\n", x);
            } else {
                printf("%d nao existe\n", x);
            }
        } else if (strcmp(op, "INFIXA") == 0) {
            prim = 1;
            infixa(r, &prim);
            printf("\n");
        } else if (strcmp(op, "PREFIXA") == 0) {
            prim = 1;
            prefixa(r, &prim);
            printf("\n");
        } else if (strcmp(op, "POSFIXA") == 0) {
            prim = 1;
            posfixa(r, &prim);
            printf("\n");
        }
    }

    liberar(r);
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

arvore remover(arvore r, int x) {
    if (r == NULL) {
        return NULL;
    }

    if (x < r->valor) {
        r->esq = remover(r->esq, x);
    } else if (x > r->valor) {
        r->dir = remover(r->dir, x);
    } else {
        if (r->esq == NULL) {
            arvore temp = r->dir;
            free(r);
            return temp;
        }
        if (r->dir == NULL) {
            arvore temp = r->esq;
            free(r);
            return temp;
        }

        // Substitui pelo maior elemento da subarvore esquerda (antecessor)
        arvore ant = r->esq;
        while (ant->dir != NULL) {
            ant = ant->dir;
        }
        r->valor = ant->valor;
        r->esq = remover(r->esq, ant->valor);
    }

    return r;
}

int buscar(arvore r, int x) {
    if (r == NULL) return 0;
    if (r->valor == x) return 1;
    if (x < r->valor) return buscar(r->esq, x);
    return buscar(r->dir, x);
}

void infixa(arvore r, int *prim) {
    if (r != NULL) {
        infixa(r->esq, prim);
        if (!(*prim)) printf(" ");
        printf("%d", r->valor);
        *prim = 0;
        infixa(r->dir, prim);
    }
}

void prefixa(arvore r, int *prim) {
    if (r != NULL) {
        if (!(*prim)) printf(" ");
        printf("%d", r->valor);
        *prim = 0;
        prefixa(r->esq, prim);
        prefixa(r->dir, prim);
    }
}

void posfixa(arvore r, int *prim) {
    if (r != NULL) {
        posfixa(r->esq, prim);
        posfixa(r->dir, prim);
        if (!(*prim)) printf(" ");
        printf("%d", r->valor);
        *prim = 0;
    }
}

void liberar(arvore r) {
    if (r != NULL) {
        liberar(r->esq);
        liberar(r->dir);
        free(r);
    }
}

