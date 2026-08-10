// WILSON BERTONCELLO JUNIOR
// GRR 20240430

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "fila.h"

// Cria uma fila vazia.
// Retorno: ponteiro para a fila criada ou NULL se erro.
struct fila_t *fila_cria () {
    struct fila_t *nova_fila = (struct fila_t *) malloc(sizeof(struct fila_t));

    if (!nova_fila) {
        return NULL;
    }

    memset(nova_fila, 0, sizeof(struct fila_t));

    return nova_fila;
}

// Libera todas as estruturas de dados da fila, inclusive os itens.
// Retorno: NULL.
struct fila_t *fila_destroi (struct fila_t *f) {
    // Se a fila não existir
    if (!f) {
        return NULL;
    }

    struct fila_nodo_t *aux = f->prim;
    struct fila_nodo_t *prox;

    // Liberando os nodos
    while (aux) {
        prox = aux->prox;
        free(aux);
        aux = prox;
    }

    // Liberando a estrutura de controle da fila
    free(f);
    return NULL;
}

// Insere o item na fila
// Inserir duas vezes o mesmo item (o mesmo ponteiro) é um erro.
// Retorno: número de itens na fila após a operação ou -1 se erro.
int fila_insere (struct fila_t *f, void *item) {
    // Se a fila não existir ou se o item for inválido
    if (!f || !item) {
        return -1;
    }

    // Verificando se o item já está na fila
    struct fila_nodo_t *aux = f->prim;

    while (aux) {
        if (aux->item == item) {
            return -1;
        }
    
        aux = aux->prox;    
    }

    // Alocando memória para o novo nodo
    struct fila_nodo_t *novo_nodo = (struct fila_nodo_t *) malloc(sizeof(struct fila_nodo_t));

    if (!novo_nodo) {
        return -1;
    }

    memset(novo_nodo, 0, sizeof(struct fila_nodo_t));

    // Inserindo o item no novo nodo
    novo_nodo->item = item;

    // Se a fila estiver vazia insere no início
    if (!f->num) {
        f->prim = novo_nodo;
        f->fim = novo_nodo;
        return ++f->num;    
    }

    // Inserindo no fim (FIFO)
    f->fim->prox = novo_nodo;
    f->fim = novo_nodo;

    return ++f->num;
}

// Retira o primeiro item da fila e o devolve
// Retorno: ponteiro para o item retirado ou NULL se fila vazia ou erro.
void *fila_retira (struct fila_t *f) {
    // Se a fila não existir, estiver vazia, ou se os ponteiros para retorno forem inálidos
    if (!f || !f->num) {
        return NULL;
    }

    // Retirando o item do início da fila
    struct fila_nodo_t *aux = f->prim;

    f->prim = aux->prox;
    f->num--;

    if (!f->num) {    // Caso a fila tenha ficado vazia
        f->fim = NULL;    
    }

    // Retornando o nodo retirado
    void *item = aux->item;

    // Liberando a mempória do nodo retirado
    free (aux);

    return item;
}

// Informa o número de itens na fila.
// Retorno: N >= 0 ou -1 se erro.
int fila_tamanho (struct fila_t *f) {
    // Se a fila não existir
    if (!f) {
        return -1;
    }

    return f->num;
}

// Imprime o conteúdo da fila 
void fila_imprime (struct fila_t *f) {
    // Se a fila não existir ou estiver vazia
    if (!f || !f->num) {
        return;
    }

    struct fila_nodo_t *aux = f->prim;

    while (aux) {
        printf("%d", *(int *) aux->item);
        aux = aux->prox;

        if (aux) {
            printf(" ");
        }
    }
}