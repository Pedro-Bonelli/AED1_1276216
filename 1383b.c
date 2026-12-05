/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Pedro Henrique Bonelli Silva
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1383
Data        : 01/12/2026
Observacao  : Data referente a ultima alteracao/passagem do codigo
Objetivo    : Verificar se o Sudoku esta correto usando alocacao dinamica de matriz.
Dificuldade : Alocar e liberar a matriz 9x9 dinamicamente em cada instancia.
Uso de IA   : Usei para corrigir a alocacao da matriz e adaptar pro judge
-------------------------------------------------------------------------- */

#include <stdio.h>
#include <stdlib.h>

int VerificaLinha(int **sudoku);
int VerificaColuna(int **sudoku);
int VerificaQuadrante(int **sudoku);

int main() {
    int n;
    int **sudoku;

    scanf("%d", &n);

    for (int k = 1; k <= n; k++) {
        sudoku = malloc(9 * sizeof(int *));
        for (int i = 0; i < 9; i++) {
            sudoku[i] = malloc(9 * sizeof(int));
        }

        for (int i = 0; i < 9; i++) {
            for (int j = 0; j < 9; j++) {
                scanf("%d", &sudoku[i][j]);
            }
        }

        int valido = VerificaLinha(sudoku);
        if (valido == 1) {
            valido = VerificaColuna(sudoku);
        }
        if (valido == 1) {
            valido = VerificaQuadrante(sudoku);
        }

        printf("Instancia %d\n", k);
        if (valido == 1) {
            printf("SIM\n");
        } else {
            printf("NAO\n");
        }
        printf("\n");

        for (int i = 0; i < 9; i++) {
            free(sudoku[i]);
        }
        free(sudoku);
    }

    return 0;
}

int VerificaLinha(int **sudoku) {
    for (int i = 0; i < 9; i++) {
        int marca[10] = {0};

        for (int j = 0; j < 9; j++) {
            int num = sudoku[i][j];
            if (num < 1 || num > 9 || marca[num] == 1) {
                return 0;
            }
            marca[num] = 1;
        }
    }

    return 1;
}

int VerificaColuna(int **sudoku) {
    for (int j = 0; j < 9; j++) {
        int marca[10] = {0};

        for (int i = 0; i < 9; i++) {
            int num = sudoku[i][j];
            if (num < 1 || num > 9 || marca[num] == 1) {
                return 0;
            }
            marca[num] = 1;
        }
    }

    return 1;
}

int VerificaQuadrante(int **sudoku) {
    for (int m = 0; m < 9; m += 3) {
        for (int n = 0; n < 9; n += 3) {
            int marca[10] = {0};

            for (int i = 0; i < 3; i++) {
                for (int j = 0; j < 3; j++) {
                    int num = sudoku[m + i][n + j];
                    if (num < 1 || num > 9 || marca[num] == 1) {
                        return 0;
                    }
                    marca[num] = 1;
                }
            }
        }
    }

    return 1;
}
