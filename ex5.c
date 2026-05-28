#include <stdio.h>
#include <stdlib.h>

/* ---- BST ---- */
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

/* Busca na BST contando comparacoes */
int buscarBST(No* raiz, int valor, int* comparacoes) {
    if (raiz == NULL) {
        (*comparacoes)++;
        return 0; /* nao encontrado */
    }
    (*comparacoes)++;
    if (raiz->valor == valor) return 1;
    if (valor < raiz->valor)
        return buscarBST(raiz->esquerda, valor, comparacoes);
    return buscarBST(raiz->direita, valor, comparacoes);
}

void liberarArvore(No* raiz) {
    if (raiz != NULL) {
        liberarArvore(raiz->esquerda);
        liberarArvore(raiz->direita);
        free(raiz);
    }
}

/* ---- Busca sequencial ---- */
int buscaSequencial(int* vetor, int tamanho, int valor, int* comparacoes) {
    for (int i = 0; i < tamanho; i++) {
        (*comparacoes)++;
        if (vetor[i] == valor)
            return 1;
    }
    return 0;
}

int main(void) {
    int valores[] = {45, 12, 78, 33, 90, 5, 61, 27, 55, 83,
                     19, 70, 38, 96, 7, 42, 75, 3, 50, 88};
    int n = sizeof(valores) / sizeof(valores[0]);

    /* Monta vetor e arvore com os mesmos dados */
    int vetor[20];
    No* raiz = NULL;
    for (int i = 0; i < n; i++) {
        vetor[i] = valores[i];
        raiz = inserir(raiz, valores[i]);
    }

    int alvo = 75;
    printf("Valor buscado: %d\n\n", alvo);

    /* Busca sequencial */
    int compSeq = 0;
    int acheiSeq = buscaSequencial(vetor, n, alvo, &compSeq);
    printf("Busca sequencial:\n");
    printf("  %s\n", acheiSeq ? "Encontrado." : "Nao encontrado.");
    printf("  Comparacoes: %d\n\n", compSeq);

    /* Busca na BST */
    int compBST = 0;
    int acheiBST = buscarBST(raiz, alvo, &compBST);
    printf("Busca na arvore:\n");
    printf("  %s\n", acheiBST ? "Encontrado." : "Nao encontrado.");
    printf("  Comparacoes: %d\n\n", compBST);

    /* Resultado */
    if (compBST < compSeq)
        printf("A BST foi mais eficiente (%d vs %d comparacoes).\n",
               compBST, compSeq);
    else
        printf("A busca sequencial foi mais eficiente neste caso.\n");

    liberarArvore(raiz);
    return 0;
}
