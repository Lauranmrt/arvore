#include <stdio.h>
#include <stdlib.h>

typedef struct no{
    int conteudo;
    struct no *esquerda, *direita;
} No;

typedef struct{
    No *raiz;
} avb;

void inserirnoEsquerda(No *no, int valor);
void inserirnoDireita(No *no, int valor);

void inserirnovono(avb *arv, int valor){
    if(arv->raiz == NULL){
        No *novoNo = (No*)malloc(sizeof(No));
        novoNo->conteudo = valor;
        novoNo->esquerda = NULL;
        novoNo->direita = NULL;
        arv->raiz = novoNo;
    }
    else{
        if(valor < arv->raiz->conteudo)
            inserirnoEsquerda(arv->raiz, valor);
        if(valor > arv->raiz->conteudo)
            inserirnoDireita(arv->raiz, valor);
    }
}

void inserirnoEsquerda(No *no, int valor){
    if(no->esquerda == NULL){
        No *novoNO = (No *)malloc(sizeof(No));
        novoNO->conteudo = valor;
        novoNO->esquerda = NULL;
        novoNO->direita = NULL;
        no->esquerda = novoNO;
    }else{
        if(valor < no->esquerda->conteudo)
            inserirnoEsquerda(no->esquerda, valor);
        if(valor > no->esquerda->conteudo)
            inserirnoDireita(no->esquerda, valor);
    }
}

void inserirnoDireita(No *no, int valor){
    if(no->direita == NULL){
        No *novoNO = (No *)malloc(sizeof(No));
        novoNO->conteudo = valor;
        novoNO->esquerda = NULL;
        novoNO->direita = NULL;
        no->direita = novoNO;
    }else{
        if(valor > no->direita->conteudo)
            inserirnoDireita(no->direita, valor);
        if(valor < no->direita->conteudo)
            inserirnoEsquerda(no->direita, valor);
    }
}


void imprimirarvore(No *raiz){
    if(raiz != NULL){
        imprimirarvore(raiz->esquerda);
        printf("%d ", raiz->conteudo);
        imprimirarvore(raiz->direita);
    }
}


No* novainsercao(No* raiz, int valor){
    if(raiz == NULL){
        No *novo = (No*)malloc(sizeof(No));
        novo->conteudo = valor;
        novo->esquerda = NULL;
        novo->direita = NULL;
        return novo;
    }

    if(valor < raiz->conteudo)
        raiz->esquerda = novainsercao(raiz->esquerda, valor);

    if(valor > raiz->conteudo)
        raiz->direita = novainsercao(raiz->direita, valor);

    return raiz;
}

int tamanho(No *raiz){
    if(raiz == NULL)
        return 0;
    else
        return 1 + tamanho(raiz->esquerda) + tamanho(raiz->direita);
}


int buscar(No *raiz, int chave){
    if(raiz == NULL){
        return -1;
    }else{
        if(chave == raiz->conteudo){
            return raiz->conteudo;
        }else{
            if(chave < raiz->conteudo){
                return buscar(raiz->esquerda, chave);
            }else{
                return buscar(raiz->direita, chave);
            }
        }
    }
}

No* remover_folha(No *raiz, int chave){
    if(raiz == NULL){
        printf("Valor nao encontrado\n");
        return NULL;
    }

    if(chave < raiz->conteudo){
        raiz->esquerda = remover_folha(raiz->esquerda, chave);
    }
    else if(chave > raiz->conteudo){
        raiz->direita = remover_folha(raiz->direita, chave);
    }
    else{
        if(raiz->esquerda == NULL && raiz->direita == NULL){
            free(raiz);
            return NULL;
        }
    }

    return raiz;
}

No* remover_um_filho(No *raiz, int chave){
    if(raiz == NULL){
        printf("Valor não encontrado\n");
        return NULL;
    }

    if(chave < raiz->conteudo){
        raiz->esquerda = remover_um_filho(raiz->esquerda, chave);
    }
    else if(chave > raiz->conteudo){
        raiz->direita = remover_um_filho(raiz->direita, chave);
    }
    else{
        if(raiz->esquerda == NULL && raiz->direita != NULL){
            No *aux = raiz->direita;
            free(raiz);
            return aux;
        }
        else if(raiz->direita == NULL && raiz->esquerda != NULL){
            No *aux = raiz->esquerda;
            free(raiz);
            return aux;
        }
    }

    return raiz;
}

No* menorValor(No* no){
    while(no->esquerda != NULL)
        no = no->esquerda;
    return no;
}

No* remover_dois_filhos(No *raiz, int chave){
    if(raiz == NULL){
        printf("Valor não encontrado\n");
        return NULL;
    }

    if(chave < raiz->conteudo){
        raiz->esquerda = remover_dois_filhos(raiz->esquerda, chave);
    }
    else if(chave > raiz->conteudo){
        raiz->direita = remover_dois_filhos(raiz->direita, chave);
    }
    else{
        if(raiz->esquerda != NULL && raiz->direita != NULL){
            No *aux = menorValor(raiz->direita);
            raiz->conteudo = aux->conteudo;
            raiz->direita = remover_dois_filhos(raiz->direita, aux->conteudo);
        }
    }

    return raiz;
}