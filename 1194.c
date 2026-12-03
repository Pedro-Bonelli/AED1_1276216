/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Pedro Henrique Bonelli Silva
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1194
Data        : 01/12/2026
Objetivo    : Ler a pre-order, in-order de uma árvore e imprimir a post-order
Dificuldade : A lógica recursiva
Uso de IA   : Para revisar minha lógica pra resolução do problema
-------------------------------------------------------------------------- */

#include <stdio.h>
#include <stdlib.h>

typedef struct cel{
    char caractere;
    struct cel *esq;
    struct cel *dir;
}celula;

typedef celula* arvore;

arvore reconstruir(char *, char *, int, int, int*);
void imprimir(arvore);
void liberar(arvore);

int main(){
    arvore r = NULL;
    int casos;
    scanf("%d", &casos);

    for(int i = 0; i < casos; i++){
        int n;

        scanf("%d", &n);

        char *pre_ord = malloc((n + 1) *sizeof(char)); //Alocação do vetor que armazena a pre-order
        char *in_ord = malloc((n + 1) *sizeof(char)); //Alocação do vetor que armazena a in-order

        scanf("%s", pre_ord);
        scanf("%s", in_ord);

        int indice = 0;

        arvore r = reconstruir(pre_ord, in_ord, 0, n - 1, &indice);

        imprimir(r);
        printf("\n");

        liberar(r);
        free(pre_ord);
        free(in_ord);

    }
}

arvore reconstruir(char *pre, char *in, int inicio, int fim, int *indice){
    if(inicio > fim){
        return NULL;
    }

    //Pegar a raíz na pre ordem
    char raiz = pre[*indice];
    (*indice)++;

    //Buscar a raíz na em ordem
    int pos;
    for(pos = inicio; pos <= fim; pos++){
        if(in[pos] == raiz){
            break;
        }
    }

    //Inserir raíz encontrada
    arvore r = malloc(sizeof(celula));
    r->caractere = raiz;
    r->esq = NULL;
    r->dir = NULL;

    r->esq = reconstruir(pre, in, inicio, pos - 1, indice);
    r->dir = reconstruir(pre, in, pos + 1, fim, indice);

    return r;
}

void liberar(arvore r) {
    if (r == NULL) {
        return;
    }

    liberar(r->esq);
    liberar(r->dir);
    free(r);
}

void imprimir(arvore r){
    if(r != NULL){
        imprimir(r->esq);
        imprimir(r->dir);
        printf("%c", r->caractere);
    }
}