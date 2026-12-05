/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Pedro Henrique Bonelli Silva
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1172
Data        : 01/12/2026
Observacao  : Data referente a ultima alteracao/passagem do codigo
Objetivo    : Substituir valores nulos ou negativos de um vetor de 10 posicoes usando apenas ponteiros.
Dificuldade : Percorrer e alterar o vetor utilizando aritmetica de ponteiros sem colchetes.
Uso de IA   : Ajuda para fazer o codigo usando apenas ponteiros sem colchetes
-------------------------------------------------------------------------- */

#include <stdio.h>
#include <stdlib.h>

int main() {
    int *v = malloc(10 * sizeof(int));

    for (int i = 0; i < 10; i++) {
        scanf("%d", v + i);
        if (*(v + i) <= 0) {
            *(v + i) = 1;
        }
    }

    for (int i = 0; i < 10; i++) {
        printf("X[%d] = %d\n", i, *(v + i));
    }

    free(v);
    return 0;
}

