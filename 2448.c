/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Pedro Henrique Bonelli Silva
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/2448
Data        : 02/12/2026
Observacao  : Data referente a ultima alteracao/passagem do codigo
Objetivo    : Calcular o tempo total do carteiro usando busca binaria nas casas.
Dificuldade : Evitar busca linear usando busca binaria para nao exceder o tempo.
Uso de IA   : Usei para revisar a busca binaria e ajudar na implementacao
-------------------------------------------------------------------------- */

#include <stdio.h>
#include <stdlib.h>

int busca_bin(int *v, int n, int x);

int main() {
    int n, m;
    scanf("%d %d", &n, &m);

    int *casas = malloc(n * sizeof(int));
    for (int i = 0; i < n; i++) {
        scanf("%d", &casas[i]);
    }

    int pos = 0, dest;
    long long dist = 0;

    for (int i = 0; i < m; i++) {
        scanf("%d", &dest);
        int nova_pos = busca_bin(casas, n, dest);
        int diff = nova_pos - pos;
        if (diff < 0) {
            diff = -diff;
        }
        dist += diff;
        pos = nova_pos;
    }

    printf("%lld\n", dist);
    free(casas);

    return 0;
}

int busca_bin(int *v, int n, int x) {
    int ini = 0, fim = n - 1;

    while (ini <= fim) {
        int meio = ini + (fim - ini) / 2;
        if (v[meio] == x) {
            return meio;
        }
        if (v[meio] < x) {
            ini = meio + 1;
        } else {
            fim = meio - 1;
        }
    }

    return -1;
}

