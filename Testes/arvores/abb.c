#include <stdio.h>
#include <stdlib.h>

typedef struct cel{
    int valor;
    struct cel *esq;
    struct cel *dir;
}celula;

typedef celula* arvore;

arvore inserir(arvore, int);
int altura(arvore);
void imprimir(arvore);
arvore remover(arvore, int);

int main(){
    arvore r = NULL;
    int n, x, x2;

    printf("\nN de elementos: ");
    scanf("%d", &n);

    for(int i = 0; i < n; i++){
        printf("\nN: ");
        scanf("%d", &x);
        r = inserir(r, x);
    }

    imprimir(r);
    printf("\nAltura: %d", altura(r));

    printf("\nN que gostaria de remover: ");
    scanf("%d", &x2);
    r = remover(r, x2);

    imprimir(r);
}

arvore inserir(arvore r, int conteudo){
    if(r == NULL){
        r = malloc(sizeof(celula));
        r->valor = conteudo;
        r->esq = NULL;
        r->dir = NULL;
    }

    else if(conteudo < r->valor){
        r->esq = inserir(r->esq, conteudo);
    }

    else if(conteudo > r->valor){
        r->dir = inserir(r->dir, conteudo);
    }

    return r;
}

int altura(arvore r){
    if(r == NULL){
        return 0;
    }

    if(r->esq == NULL && r->dir == NULL){
        return 0;
    }

    int e = altura(r->esq);
    int d = altura(r->dir);

    if(e > d){
        return e + 1;
    }
    else{
        return d + 1;
    }
}

void imprimir(arvore r){
    if(r != NULL){
        imprimir(r->esq);
        printf("\t%d", r->valor);
        imprimir(r->dir);
    }
}

arvore remover(arvore r, int n_rem){
    if(r == NULL){
        return NULL;
    }

    if(n_rem < r->valor){
        r->esq = remover(r->esq, n_rem);
    }
    
    if(n_rem > r->valor){
        r->dir = remover(r->dir, n_rem);
    }

    else{
        //caso 1
        if(r->esq == NULL && r->dir == NULL){
            free(r);
            return NULL;
        }

        //caso 2
        if(r->esq == NULL){
            arvore temp = r->dir;
            free(r);
            return temp;
        }
        else if(r->dir == NULL){
            arvore temp2 = r->esq;
            free(r);
            return temp2;
        }

        //caso 3
        else{
            arvore temp3 = r->dir;

            while(temp3->esq != NULL){
                temp3 = temp3->esq;
            }

            r->valor = temp3->valor;
            r->dir = remover(r->dir, temp3->valor);
        }
    }

    return r;
}