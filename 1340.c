/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Pedro Henrique Bonelli Silva
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1340
Data        : 02/12/2026
Observacao  : Data referente a ultima alteracao/passagem do codigo
Objetivo    : Identificar se as operacoes correspondem a pilha, fila ou fila de prioridade.
Dificuldade : Simular as tres estruturas ao mesmo tempo mantendo o heap maximo.
Uso de IA   : Ajuda para entender como simular as tres estruturas e montar o codigo
-------------------------------------------------------------------------- */

#include <stdio.h>

void subir_heap(int h[], int i);
void descer_heap(int h[], int tam, int i);

int main() {
    int n, op, x;

    while (scanf("%d", &n) != EOF) {
        int p[1005], topo = 0;
        int f[1005], ini = 0, fim = 0;
        int h[1005], tam = 0;
        int eh_p = 1, eh_f = 1, eh_h = 1;

        for (int i = 0; i < n; i++) {
            scanf("%d %d", &op, &x);

            if (op == 1) {
                if (eh_p) {
                    p[topo++] = x;
                }
                if (eh_f) {
                    f[fim++] = x;
                }
                if (eh_h) {
                    h[tam] = x;
                    subir_heap(h, tam);
                    tam++;
                }
            } else {
                if (eh_p) {
                    if (topo == 0 || p[--topo] != x) {
                        eh_p = 0;
                    }
                }
                if (eh_f) {
                    if (ini == fim || f[ini++] != x) {
                        eh_f = 0;
                    }
                }
                if (eh_h) {
                    if (tam == 0 || h[0] != x) {
                        eh_h = 0;
                    } else {
                        h[0] = h[--tam];
                        descer_heap(h, tam, 0);
                    }
                }
            }
        }

        int soma = eh_p + eh_f + eh_h;
        if (soma == 0) {
            printf("impossible\n");
        } else if (soma > 1) {
            printf("not sure\n");
        } else if (eh_p) {
            printf("stack\n");
        } else if (eh_f) {
            printf("queue\n");
        } else {
            printf("priority queue\n");
        }
    }

    return 0;
}

void subir_heap(int h[], int i) {
    while (i > 0) {
        int pai = (i - 1) / 2;
        if (h[pai] >= h[i]) {
            break;
        }
        int aux = h[pai];
        h[pai] = h[i];
        h[i] = aux;
        i = pai;
    }
}

void descer_heap(int h[], int tam, int i) {
    while (1) {
        int esq = 2 * i + 1;
        int dir = 2 * i + 2;
        int maior = i;

        if (esq < tam && h[esq] > h[maior]) {
            maior = esq;
        }
        if (dir < tam && h[dir] > h[maior]) {
            maior = dir;
        }
        if (maior == i) {
            break;
        }

        int aux = h[i];
        h[i] = h[maior];
        h[maior] = aux;
        i = maior;
    }
}

