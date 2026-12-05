/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Pedro Henrique Bonelli Silva
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1191
Data        : 03/12/2026
Observacao  : Data referente a ultima alteracao/passagem do codigo
Objetivo    : Reconstruir uma arvore binaria a partir da pre-ordem e em-ordem e imprimir a pos-ordem.
Dificuldade : Dividir o vetor em-ordem recursivamente usando o indice da pre-ordem.
Uso de IA   : Ajuda para revisar a logica recursiva e montar o codigo em C
-------------------------------------------------------------------------- */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct cel {
    char c;
    struct cel *esq;
    struct cel *dir;
} celula;

typedef celula* arvore;

arvore montar(char pre[], char in[], int ini, int fim, int *pos_pre);
void pos_ordem(arvore r);
void liberar(arvore r);

int main() {
    char pre[100], in[100];

    while (scanf("%s %s", pre, in) != EOF) {
        int tam = (int)strlen(in);
        int pos_pre = 0;

        arvore r = montar(pre, in, 0, tam - 1, &pos_pre);
        pos_ordem(r);
        printf("\n");

        liberar(r);
    }

    return 0;
}

arvore montar(char pre[], char in[], int ini, int fim, int *pos_pre) {
    if (ini > fim) {
        return NULL;
    }

    arvore novo = malloc(sizeof(celula));
    novo->c = pre[(*pos_pre)++];
    novo->esq = NULL;
    novo->dir = NULL;

    if (ini == fim) {
        return novo;
    }

    int meio = ini;
    while (meio <= fim && in[meio] != novo->c) {
        meio++;
    }

    novo->esq = montar(pre, in, ini, meio - 1, pos_pre);
    novo->dir = montar(pre, in, meio + 1, fim, pos_pre);

    return novo;
}

void pos_ordem(arvore r) {
    if (r != NULL) {
        pos_ordem(r->esq);
        pos_ordem(r->dir);
        printf("%c", r->c);
    }
}

void liberar(arvore r) {
    if (r != NULL) {
        liberar(r->esq);
        liberar(r->dir);
        free(r);
    }
}

