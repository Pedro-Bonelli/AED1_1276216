/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Pedro Henrique Bonelli Silva
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1080
Data        : 01/12/2026
Observacao  : Data referente a ultima alteracao/passagem do codigo
Objetivo    : Ler 100 inteiros em vetor alocado dinamicamente e printar o maior e sua posicao.
Dificuldade : 
Uso de IA   : Para ajustar a alocacao dinamica e deixar no formato do beecrowd
-------------------------------------------------------------------------- */

#include <stdio.h>
#include <stdlib.h>

int main() {
    int n = 100;
    int *v = malloc(n * sizeof(int));
    int maiorV, pos;

    for (int i = 0; i < n; i++) {
        scanf("%d", &v[i]);
    }

    maiorV = v[0];
    pos = 1;
    for (int i = 1; i < n; i++) {
        if (v[i] > maiorV) {
            maiorV = v[i];
            pos = i + 1;
        }
    }

    printf("%d\n", maiorV);
    printf("%d\n", pos);

    free(v);

    return 0;
}
