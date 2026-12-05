/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Pedro Henrique Bonelli Silva
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1085
Data        : 05/12/2026
Observacao  : Data referente a ultima alteracao/passagem do codigo
Objetivo    : Encontrar a menor sequencia de palavras entre dois idiomas sem repetir letra inicial seguida.
Dificuldade : Modelar o estado no Dijkstra incluindo a inicial da ultima palavra usada.
Uso de IA   : Para entender como montar os estados no caminho minimo e implementar
-------------------------------------------------------------------------- */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define INF 1000000000
#define MAX_ID 4010
#define HASH_TAM 8192

typedef struct cel {
    int dest;
    int peso;
    int letra;
    struct cel *seg;
} aresta;

typedef struct no_hash {
    char nome[55];
    int id;
    struct no_hash *seg;
} entrada_hash;

typedef struct {
    int dist;
    int u;
    int letra;
} item_heap;

int obter_id(char nome[], entrada_hash *tab[], int *n_id);
void add_aresta(int u, int v, int peso, int letra, aresta *grafo[]);
void push_heap(item_heap h[], int *tam, item_heap x);
item_heap pop_heap(item_heap h[], int *tam);
void liberar_grafo(aresta *grafo[], int n_id);
void liberar_hash(entrada_hash *tab[]);

int dist[MAX_ID][27];
item_heap heap[MAX_ID * 27 * 4];

int main() {
    int m;
    char s_orig[55], s_dest[55], u_str[55], v_str[55], pal[55];

    while (scanf("%d", &m) == 1 && m != 0) {
        entrada_hash *tab[HASH_TAM] = {NULL};
        aresta *grafo[MAX_ID] = {NULL};
        int n_id = 0;

        scanf("%s %s", s_orig, s_dest);
        int orig = obter_id(s_orig, tab, &n_id);
        int dest = obter_id(s_dest, tab, &n_id);

        for (int i = 0; i < m; i++) {
            scanf("%s %s %s", u_str, v_str, pal);
            int u = obter_id(u_str, tab, &n_id);
            int v = obter_id(v_str, tab, &n_id);
            int tam = (int)strlen(pal);
            int letra = pal[0] - 'a';

            add_aresta(u, v, tam, letra, grafo);
            add_aresta(v, u, tam, letra, grafo);
        }

        for (int i = 0; i < n_id; i++) {
            for (int c = 0; c < 27; c++) {
                dist[i][c] = INF;
            }
        }

        int tam_h = 0;
        dist[orig][26] = 0; // 26 indica estado inicial sem letra anterior
        push_heap(heap, &tam_h, (item_heap){0, orig, 26});

        while (tam_h > 0) {
            item_heap atual = pop_heap(heap, &tam_h);
            if (atual.dist > dist[atual.u][atual.letra]) {
                continue;
            }

            aresta *aux = grafo[atual.u];
            while (aux != NULL) {
                if (aux->letra != atual.letra) {
                    int nd = atual.dist + aux->peso;
                    if (nd < dist[aux->dest][aux->letra]) {
                        dist[aux->dest][aux->letra] = nd;
                        push_heap(heap, &tam_h, (item_heap){nd, aux->dest, aux->letra});
                    }
                }
                aux = aux->seg;
            }
        }

        int resp = INF;
        for (int c = 0; c < 26; c++) {
            if (dist[dest][c] < resp) {
                resp = dist[dest][c];
            }
        }

        if (resp == INF) {
            printf("impossivel\n");
        } else {
            printf("%d\n", resp);
        }

        liberar_grafo(grafo, n_id);
        liberar_hash(tab);
    }

    return 0;
}

int obter_id(char nome[], entrada_hash *tab[], int *n_id) {
    unsigned int h = 0;
    for (int i = 0; nome[i] != '\0'; i++) {
        h = h * 31 + (unsigned char)nome[i];
    }
    h %= HASH_TAM;

    entrada_hash *atual = tab[h];
    while (atual != NULL) {
        if (strcmp(atual->nome, nome) == 0) {
            return atual->id;
        }
        atual = atual->seg;
    }

    entrada_hash *novo = malloc(sizeof(entrada_hash));
    strcpy(novo->nome, nome);
    novo->id = (*n_id)++;
    novo->seg = tab[h];
    tab[h] = novo;
    return novo->id;
}

void add_aresta(int u, int v, int peso, int letra, aresta *grafo[]) {
    aresta *nova = malloc(sizeof(aresta));
    nova->dest = v;
    nova->peso = peso;
    nova->letra = letra;
    nova->seg = grafo[u];
    grafo[u] = nova;
}

void push_heap(item_heap h[], int *tam, item_heap x) {
    int i = (*tam)++;
    h[i] = x;

    while (i > 0) {
        int pai = (i - 1) / 2;
        if (h[pai].dist <= h[i].dist) break;
        item_heap aux = h[pai];
        h[pai] = h[i];
        h[i] = aux;
        i = pai;
    }
}

item_heap pop_heap(item_heap h[], int *tam) {
    item_heap topo = h[0];
    h[0] = h[--(*tam)];

    int i = 0;
    while (1) {
        int esq = 2 * i + 1;
        int dir = 2 * i + 2;
        int menor = i;

        if (esq < *tam && h[esq].dist < h[menor].dist) menor = esq;
        if (dir < *tam && h[dir].dist < h[menor].dist) menor = dir;
        if (menor == i) break;

        item_heap aux = h[i];
        h[i] = h[menor];
        h[menor] = aux;
        i = menor;
    }

    return topo;
}

void liberar_grafo(aresta *grafo[], int n_id) {
    for (int i = 0; i < n_id; i++) {
        aresta *atual = grafo[i];
        while (atual != NULL) {
            aresta *aux = atual;
            atual = atual->seg;
            free(aux);
        }
    }
}

void liberar_hash(entrada_hash *tab[]) {
    for (int i = 0; i < HASH_TAM; i++) {
        entrada_hash *atual = tab[i];
        while (atual != NULL) {
            entrada_hash *aux = atual;
            atual = atual->seg;
            free(aux);
        }
    }
}

