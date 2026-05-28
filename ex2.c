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

int contarNos(No* raiz) {
    if (raiz == NULL) return 0;
    return 1 + contarNos(raiz->esquerda) + contarNos(raiz->direita);
}

int contarFolhas(No* raiz) {
    if (raiz == NULL) return 0;
    if (raiz->esquerda == NULL && raiz->direita == NULL) return 1;
    return contarFolhas(raiz->esquerda) + contarFolhas(raiz->direita);
}

int contarNosComDoisFilhos(No* raiz) {
    if (raiz == NULL) return 0;
    int atual = (raiz->esquerda != NULL && raiz->direita != NULL) ? 1 : 0;
    return atual
         + contarNosComDoisFilhos(raiz->esquerda)
         + contarNosComDoisFilhos(raiz->direita);
}

int altura(No* raiz) {
    if (raiz == NULL) return 0;
    int altEsq = altura(raiz->esquerda);
    int altDir = altura(raiz->direita);
    return 1 + (altEsq > altDir ? altEsq : altDir);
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
     *     / \    \
     *    20  40   80
     */
    No* raiz = NULL;
    int valores[] = {50, 30, 70, 20, 40, 80};
    int n = sizeof(valores) / sizeof(valores[0]);
    for (int i = 0; i < n; i++)
        raiz = inserir(raiz, valores[i]);

    printf("Total de nos: %d\n",             contarNos(raiz));
    printf("Total de folhas: %d\n",           contarFolhas(raiz));
    printf("Nos com dois filhos: %d\n",       contarNosComDoisFilhos(raiz));
    printf("Altura: %d\n",                    altura(raiz));

    liberarArvore(raiz);
    return 0;
}
