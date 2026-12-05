/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Pedro Henrique Bonelli Silva
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1025
Data        : 05/12/2026
Observacao  : Data referente a ultima alteracao/passagem do codigo
Objetivo    : Ordenar os marmores e encontrar a primeira ocorrencia de cada consulta.
Dificuldade : Garantir que a busca binaria retorne a primeira posicao em casos repetidos.
Uso de IA   : Ajuda para adaptar a busca binaria pro primeiro elemento e montar o codigo
-------------------------------------------------------------------------- */

#include <stdio.h>
#include <stdlib.h>

int cmp_asc(const void *a, const void *b);
int busca_prim(int *v, int n, int x);

int main() {
    int n, q, x, caso = 1;

    while (scanf("%d %d", &n, &q) == 2 && (n || q)) {
        int *v = malloc(n * sizeof(int));

        for (int i = 0; i < n; i++) {
            scanf("%d", &v[i]);
        }

        qsort(v, n, sizeof(int), cmp_asc);

        printf("CASE# %d:\n", caso++);
        for (int i = 0; i < q; i++) {
            scanf("%d", &x);
            int pos = busca_prim(v, n, x);
            if (pos != -1) {
                printf("%d found at %d\n", x, pos + 1);
            } else {
                printf("%d not found\n", x);
            }
        }

        free(v);
    }

    return 0;
}

int cmp_asc(const void *a, const void *b) {
    return (*(int *)a - *(int *)b);
}

int busca_prim(int *v, int n, int x) {
    int ini = 0, fim = n - 1, resp = -1;

    while (ini <= fim) {
        int meio = ini + (fim - ini) / 2;
        if (v[meio] == x) {
            resp = meio;
            fim = meio - 1; // continua buscando a esquerda pela primeira ocorrencia
        } else if (v[meio] < x) {
            ini = meio + 1;
        } else {
            fim = meio - 1;
        }
    }

    return resp;
}

