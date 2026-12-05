/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Pedro Henrique Bonelli Silva
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1548
Data        : 04/12/2026
Observacao  : Data referente a ultima alteracao/passagem do codigo
Objetivo    : Contar quantos alunos permanecem na mesma posicao apos ordenar as notas.
Dificuldade : Comparar a fila original com a fila ordenada em ordem decrescente.
Uso de IA   : Usei para ajudar na comparacao das posicoes e implementar em C
-------------------------------------------------------------------------- */

#include <stdio.h>
#include <stdlib.h>

int cmp_desc(const void *a, const void *b);

int main() {
    int n, m;
    int orig[1005], ord[1005];

    scanf("%d", &n);

    for (int caso = 0; caso < n; caso++) {
        scanf("%d", &m);

        for (int i = 0; i < m; i++) {
            scanf("%d", &orig[i]);
            ord[i] = orig[i];
        }

        qsort(ord, m, sizeof(int), cmp_desc);

        int cont = 0;
        for (int i = 0; i < m; i++) {
            if (orig[i] == ord[i]) {
                cont++;
            }
        }

        printf("%d\n", cont);
    }

    return 0;
}

int cmp_desc(const void *a, const void *b) {
    return (*(int *)b - *(int *)a);
}

