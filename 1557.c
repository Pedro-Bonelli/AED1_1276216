/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Pedro Henrique Bonelli Silva
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1557
Data        : 02/12/2026
Observacao  : Data referente a ultima alteracao/passagem do codigo
Objetivo    : Gerar e imprimir a matriz quadrada III com alocacao dinamica e alinhamento a direita.
Dificuldade : Calcular o numero de digitos do maior elemento para alinhar as colunas.
Uso de IA   : Usei para ajudar na alocacao da matriz e no alinhamento da saida
-------------------------------------------------------------------------- */

#include <stdio.h>
#include <stdlib.h>

int main() {
    int n;

    while (scanf("%d", &n) == 1 && n != 0) {
        int **mat = malloc(n * sizeof(int *));
        for (int i = 0; i < n; i++) {
            mat[i] = malloc(n * sizeof(int));
        }

        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                mat[i][j] = 1 << (i + j);
            }
        }

        int maior = mat[n - 1][n - 1];
        int dig = 0;
        while (maior > 0) {
            dig++;
            maior /= 10;
        }

        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                if (j > 0) printf(" ");
                printf("%*d", dig, mat[i][j]);
            }
            printf("\n");
        }
        printf("\n");

        for (int i = 0; i < n; i++) {
            free(mat[i]);
        }
        free(mat);
    }

    return 0;
}

