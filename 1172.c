/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Pedro Henrique Bonelli Silva
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1172
Data        : 24/08/2026
Objetivo    : Substituir números negativos no vetor por 1
Dificuldade : 
Uso de IA   : Não
-------------------------------------------------------------------------- */
#include <stdio.h>
#include <stdlib.h>

int main() {
    int *vetor = malloc(10 * sizeof(int));
    int *p = vetor;
    int pos = 0;

    while (p < vetor + 10) {
        scanf("%d", p);
        p++;
    }

    p = vetor;

    while (p < vetor + 10) {
        if (*p <= 0) {
            *p = 1;
        }

        printf("X[%d] = %d\n", pos, *p);

        p++;
        pos++;
    }

    free(vetor);

    return 0;
}