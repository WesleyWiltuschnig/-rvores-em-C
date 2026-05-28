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

/* O menor valor sempre esta no no mais a esquerda da arvore.
   Em uma BST, valores menores ficam sempre a esquerda, entao
   basta descer pela esquerda ate nao ter mais filho. */
int menorValor(No* raiz) {
    if (raiz->esquerda == NULL)
        return raiz->valor;
    return menorValor(raiz->esquerda);
}

/* O maior valor sempre esta no no mais a direita da arvore.
   Em uma BST, valores maiores ficam sempre a direita, entao
   basta descer pela direita ate nao ter mais filho. */
int maiorValor(No* raiz) {
    if (raiz->direita == NULL)
        return raiz->valor;
    return maiorValor(raiz->direita);
}

void liberarArvore(No* raiz) {
    if (raiz != NULL) {
        liberarArvore(raiz->esquerda);
        liberarArvore(raiz->direita);
        free(raiz);
    }
}

int main(void) {
    No* raiz = NULL;
    int valores[] = {50, 30, 70, 10, 40, 60, 80, 5, 35, 75};
    int n = sizeof(valores) / sizeof(valores[0]);

    for (int i = 0; i < n; i++)
        raiz = inserir(raiz, valores[i]);

    printf("Menor valor da arvore: %d\n", menorValor(raiz));
    printf("Maior valor da arvore: %d\n", maiorValor(raiz));

    liberarArvore(raiz);
    return 0;
}
