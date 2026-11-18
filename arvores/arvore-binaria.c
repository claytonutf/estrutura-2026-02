#include <stdio.h>
#include <stdlib.h>

/*
Compilar:

    gcc -Wall -Wextra -std=c11 arvore-binaria.c -o arvore
    ./arvore

*/

// Definição do nó da árvore
typedef struct NO {
    int info;
    struct NO* esq;
    struct NO* dir;
} NO;

// ArvBin é um ponteiro para NO
typedef NO* ArvBin;

// Cria uma árvore vazia
ArvBin* cria_ArvBin() {
    ArvBin* raiz = (ArvBin*) malloc(sizeof(ArvBin));

    if (raiz != NULL)
        *raiz = NULL;

    return raiz;
}

// Libera todos os nós da árvore
void libera_NO(NO* no) {
    if (no == NULL)
        return;

    libera_NO(no->esq);
    libera_NO(no->dir);

    free(no);
}

// Libera a estrutura da árvore
void libera_ArvBin(ArvBin* raiz) {
    if (raiz == NULL)
        return;

    libera_NO(*raiz);
    free(raiz);
}

// Insere um elemento na árvore
int insere_ArvBin(ArvBin* raiz, int valor) {
    if (raiz == NULL)
        return 0;

    NO* novo = (NO*) malloc(sizeof(NO));

    if (novo == NULL)
        return 0;

    novo->info = valor;
    novo->esq = NULL;
    novo->dir = NULL;

    if (*raiz == NULL) {
        *raiz = novo;
        return 1;
    }

    NO* atual = *raiz;

    while (1) {
        if (valor < atual->info) {
            if (atual->esq == NULL) {
                atual->esq = novo;
                return 1;
            }

            atual = atual->esq;
        }
        else {
            if (atual->dir == NULL) {
                atual->dir = novo;
                return 1;
            }

            atual = atual->dir;
        }
    }
}

// Percurso em ordem
void emOrdem(NO* no) {
    if (no == NULL)
        return;

    emOrdem(no->esq);

    printf("%d ", no->info);

    emOrdem(no->dir);
}

int main() {

    // Cria a árvore
    ArvBin* raiz = cria_ArvBin();

    if (raiz == NULL) {
        printf("Erro ao alocar memoria!\n");
        return 1;
    }

    // Insere alguns valores
    insere_ArvBin(raiz, 10);
    insere_ArvBin(raiz, 5);
    insere_ArvBin(raiz, 20);
    insere_ArvBin(raiz, 3);
    insere_ArvBin(raiz, 7);

    // Exibe o percurso em ordem
    printf("Percurso em ordem: ");
    emOrdem(*raiz);
    printf("\n");

    // Libera a árvore
    libera_ArvBin(raiz);

    return 0;
}