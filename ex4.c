#include <stdio.h>
#include <stdlib.h>

typedef struct No {
    int valor;
    struct No* esquerda;
    struct No* direita;
} No;

No* criarNo(int valor) {
    No* novo = (No*) malloc(sizeof(No));
    novo->valor = valor;
    novo->esquerda = NULL;
    novo->direita = NULL;
    return novo;
}

No* inserir(No* raiz, int valor) {
    if (raiz == NULL) return criarNo(valor);
    if (valor < raiz->valor)
        raiz->esquerda = inserir(raiz->esquerda, valor);
    else if (valor > raiz->valor)
        raiz->direita = inserir(raiz->direita, valor);
    return raiz;
}

/* Encontra o menor no da subarvore (usado para substituicao no caso 3) */
No* encontrarMinimo(No* raiz) {
    while (raiz->esquerda != NULL)
        raiz = raiz->esquerda;
    return raiz;
}

/*
 * Tres casos:
 * 1. No folha: simplesmente remove e retorna NULL.
 * 2. No com um filho: retorna o filho existente.
 * 3. No com dois filhos: substitui pelo sucessor in-order
 *    (menor valor da subarvore direita) e remove o sucessor.
 */
No* remover(No* raiz, int valor) {
    if (raiz == NULL) return NULL;

    if (valor < raiz->valor) {
        raiz->esquerda = remover(raiz->esquerda, valor);
    } else if (valor > raiz->valor) {
        raiz->direita = remover(raiz->direita, valor);
    } else {
        /* Caso 1 e 2 */
        if (raiz->esquerda == NULL) {
            No* temp = raiz->direita;
            free(raiz);
            return temp;
        }
        if (raiz->direita == NULL) {
            No* temp = raiz->esquerda;
            free(raiz);
            return temp;
        }
        /* Caso 3 */
        No* succ = encontrarMinimo(raiz->direita);
        raiz->valor = succ->valor;
        raiz->direita = remover(raiz->direita, succ->valor);
    }
    return raiz;
}

void imprimirEmOrdem(No* raiz) {
    if (raiz != NULL) {
        imprimirEmOrdem(raiz->esquerda);
        printf("%d ", raiz->valor);
        imprimirEmOrdem(raiz->direita);
    }
}

void liberarArvore(No* raiz) {
    if (raiz != NULL) {
        liberarArvore(raiz->esquerda);
        liberarArvore(raiz->direita);
        free(raiz);
    }
}

int main(void) {
    /*
     *        50
     *       /  \
     *      30   70
     *     / \  / \
     *    20 40 60 80
     */
    No* raiz = NULL;
    int valores[] = {50, 30, 70, 20, 40, 60, 80};
    int n = sizeof(valores) / sizeof(valores[0]);
    for (int i = 0; i < n; i++)
        raiz = inserir(raiz, valores[i]);

    printf("Arvore inicial em ordem: ");
    imprimirEmOrdem(raiz);
    printf("\n");

    printf("\nRemovendo 20 (no folha):\n");
    raiz = remover(raiz, 20);
    printf("Em ordem: ");
    imprimirEmOrdem(raiz);
    printf("\n");

    printf("\nRemovendo 30 (no com filho):\n");
    raiz = remover(raiz, 30);
    printf("Em ordem: ");
    imprimirEmOrdem(raiz);
    printf("\n");

    printf("\nRemovendo 50 (raiz com dois filhos):\n");
    raiz = remover(raiz, 50);
    printf("Em ordem: ");
    imprimirEmOrdem(raiz);
    printf("\n");

    liberarArvore(raiz);
    return 0;
}
