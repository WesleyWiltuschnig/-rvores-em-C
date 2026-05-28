#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Aluno {
    int matricula;
    char nome[50];
    float nota;
} Aluno;

typedef struct No {
    Aluno aluno;
    struct No* esquerda;
    struct No* direita;
} No;

No* criarNo(Aluno aluno) {
    No* novo = (No*) malloc(sizeof(No));
    novo->aluno = aluno;
    novo->esquerda = NULL;
    novo->direita = NULL;
    return novo;
}

No* inserir(No* raiz, Aluno aluno) {
    if (raiz == NULL)
        return criarNo(aluno);
    if (aluno.matricula < raiz->aluno.matricula)
        raiz->esquerda = inserir(raiz->esquerda, aluno);
    else if (aluno.matricula > raiz->aluno.matricula)
        raiz->direita = inserir(raiz->direita, aluno);
    else
        printf("Matricula %d ja cadastrada.\n", aluno.matricula);
    return raiz;
}

No* buscar(No* raiz, int matricula) {
    if (raiz == NULL || raiz->aluno.matricula == matricula)
        return raiz;
    if (matricula < raiz->aluno.matricula)
        return buscar(raiz->esquerda, matricula);
    return buscar(raiz->direita, matricula);
}

void imprimirEmOrdem(No* raiz) {
    if (raiz != NULL) {
        imprimirEmOrdem(raiz->esquerda);
        printf("%d - %s - Nota: %.1f\n",
               raiz->aluno.matricula,
               raiz->aluno.nome,
               raiz->aluno.nota);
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
    No* raiz = NULL;

    Aluno a1 = {102, "Ana",   9.0f};
    Aluno a2 = {55,  "Bruno", 8.5f};
    Aluno a3 = {180, "Carla", 7.5f};
    Aluno a4 = {30,  "Diego", 6.0f};
    Aluno a5 = {150, "Elisa", 9.5f};

    printf("Inserindo aluno %d - %s\n", a1.matricula, a1.nome);
    raiz = inserir(raiz, a1);
    printf("Inserindo aluno %d - %s\n", a2.matricula, a2.nome);
    raiz = inserir(raiz, a2);
    printf("Inserindo aluno %d - %s\n", a3.matricula, a3.nome);
    raiz = inserir(raiz, a3);
    printf("Inserindo aluno %d - %s\n", a4.matricula, a4.nome);
    raiz = inserir(raiz, a4);
    printf("Inserindo aluno %d - %s\n", a5.matricula, a5.nome);
    raiz = inserir(raiz, a5);

    printf("\nAlunos em ordem:\n");
    imprimirEmOrdem(raiz);

    printf("\nBuscar matricula 102:\n");
    No* encontrado = buscar(raiz, 102);
    if (encontrado)
        printf("Aluno encontrado: %s\n", encontrado->aluno.nome);
    else
        printf("Matricula nao encontrada.\n");

    printf("\nBuscar matricula 999:\n");
    encontrado = buscar(raiz, 999);
    if (encontrado)
        printf("Aluno encontrado: %s\n", encontrado->aluno.nome);
    else
        printf("Matricula 999 nao encontrada.\n");

    liberarArvore(raiz);
    return 0;
}
