
#include <stdio.h>

int main() {

    int casos;
    scanf("%d", &casos);

    for (int i = 0; i < casos; i++) {

        int n;
        char pre[53], in[53];

        scanf("%d %s %s", &n, pre, in);

        int indice = 0;9

        posOrdem(pre, in, 0, n - 1, &indice);

        printf("\n");
    }

    return 0;
}

void posOrdem(char pre[], char in[], int inicio, int fim, int *indice) {

    if (inicio > fim) {
        return;
    }

    char raiz = pre[*indice];
    (*indice)++;

    int pos = inicio;

    while (in[pos] != raiz) {
        pos++;
    }

    posOrdem(pre, in, inicio, pos - 1, indice);
    posOrdem(pre, in, pos + 1, fim, indice);

    printf("%c", raiz);
}

