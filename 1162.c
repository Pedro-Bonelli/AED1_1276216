/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Pedro Henrique Bonelli Silva
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1162
Data        : 04/12/2026
Observacao  : Data referente a ultima alteracao/passagem do codigo
Objetivo    : Calcular o numero minimo de trocas adjacentes para ordenar os vagoes.
Dificuldade : Contar as trocas usando ordenacao por bolha.
Uso de IA   : Ajuda para implementar a contagem de trocas e acertar a saida
-------------------------------------------------------------------------- */

#include <stdio.h>

int main() {
    int n, l;
    int v[55];

    scanf("%d", &n);

    for (int caso = 0; caso < n; caso++) {
        scanf("%d", &l);
        for (int i = 0; i < l; i++) {
            scanf("%d", &v[i]);
        }

        int trocas = 0;
        for (int i = 0; i < l - 1; i++) {
            for (int j = 0; j < l - 1 - i; j++) {
                if (v[j] > v[j + 1]) {
                    int aux = v[j];
                    v[j] = v[j + 1];
                    v[j + 1] = aux;
                    trocas++;
                }
            }
        }

        printf("Optimal train swapping takes %d swaps.\n", trocas);
    }

    return 0;
}

