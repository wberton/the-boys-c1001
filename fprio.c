// WILSON BERTONCELLO JUNIOR
// GRR 20240430

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "fprio.h"

// Cria uma fila vazia.
// Retorno: ponteiro para a fila criada ou NULL se erro.
struct fprio_t *fprio_cria () {
    struct fprio_t *nova_fila = (struct fprio_t *) malloc(sizeof(struct fprio_t));

    if (!nova_fila) {
        return NULL;
    }

    memset(nova_fila, 0, sizeof(struct fprio_t));

    return nova_fila;
}

// Libera todas as estruturas de dados da fila, inclusive os itens.
// Retorno: NULL.
struct fprio_t *fprio_destroi (struct fprio_t *f) {
    // Se a fila não existir
    if (!f) {
        return NULL;
    }

    struct fpnodo_t *aux = f->prim;
    struct fpnodo_t *prox;

    // Liberando os itens um por um
    while (aux) {
        prox = aux->prox;
        free(aux->item);
        free(aux);
        aux = prox;
    }

    // Liberando a estrutura de controle da fila
    free(f);
    return NULL;    
}

// Insere o item na fila, mantendo-a ordenada por prioridades crescentes.
// Itens com a mesma prioridade devem respeitar a politica FIFO (retirar
// na ordem em que inseriu).
// Inserir duas vezes o mesmo item (o mesmo ponteiro) é um erro.
// Retorno: número de itens na fila após a operação ou -1 se erro.
int fprio_insere (struct fprio_t *f, void *item, int tipo, int prio) {
    // Se a fila não existir ou se o item for inválido
    if (!f || !item) {
        return -1;
    }

    // Verificando se o item já está na fila
    struct fpnodo_t *aux = f->prim;

    while (aux) {
        if (aux->item == item) {
            return -1;
        }
    
        aux = aux->prox;    
    }

    // Alocando memória para o novo nodo
    struct fpnodo_t *novo_nodo = (struct fpnodo_t *) malloc(sizeof(struct fpnodo_t));

    if (!novo_nodo) {
        return -1;
    }

    memset(novo_nodo, 0, sizeof(struct fpnodo_t));

    // Inserindo o item, tipo e prioridade no novo nodo
    novo_nodo->item = item;
    novo_nodo->prio = prio;
    novo_nodo->tipo = tipo;

    // Se a fila estiver vazia insere no início
    if (!f->num) {
        f->prim = novo_nodo;
        f->fim = novo_nodo;
        return ++f->num;    
    }

    // Inserindo conforme prioridade
    struct fpnodo_t *ant = NULL;
    struct fpnodo_t *atual = f->prim;

    // Loop para percorrer a fila
    while (atual && novo_nodo->prio >= atual->prio) {
        ant = atual;
        atual = atual->prox;
    }
    
    // Inserindo no início
    if (!ant) {
        novo_nodo->prox = f->prim;
        f->prim = novo_nodo;
        return ++f->num;    
    }

    // Inserindo no meio ou no fim
    novo_nodo->prox = ant->prox;
    ant->prox = novo_nodo;

    // Atualizando o final da fila caso tenha sido colocado no fim
    if (!novo_nodo->prox) {
        f->fim = novo_nodo;    
    }

    return ++f->num;
}

// Retira o primeiro item da fila e o devolve; o tipo e a prioridade
// do item são devolvidos nos parâmetros "tipo" e "prio".
// Retorno: ponteiro para o item retirado ou NULL se fila vazia ou erro.
void *fprio_retira (struct fprio_t *f, int *tipo, int *prio) {
    // Se a fila não existir, estiver vazia, ou se os ponteiros para retorno forem inálidos
    if (!f || !f->num || !tipo || !prio) {
        return NULL;
    }

    struct fpnodo_t *aux = f->prim;

    // Retirando o item do início da fila
    f->prim = aux->prox;
    f->num--;

    if (!f->num) {    // Caso a fila tenha ficado vazia
        f->fim = NULL;    
    }

    // Retornando o nodo retirado nos parâmetros
    void *item = aux->item;
    *tipo = aux->tipo;
    *prio = aux->prio;

    // Liberando a mempória do item e do nodo retirado
    free (aux);

    return item;
}

// Informa o número de itens na fila.
// Retorno: N >= 0 ou -1 se erro.
int fprio_tamanho (struct fprio_t *f) {
    // Se a fila não existir
    if (!f) {
        return -1;
    }

    return f->num;
}

// Imprime o conteúdo da fila no formato "(tipo prio) (tipo prio) ..."
// Para cada item deve ser impresso seu tipo e sua prioridade, com um
// espaço entre valores, sem espaços antes ou depois e sem nova linha.
void fprio_imprime (struct fprio_t *f) {
    // Se a fila não existir ou estiver vazia
    if (!f || !f->num) {
        return;
    }

    struct fpnodo_t *aux = f->prim;

    while (aux) {
        printf("(%d %d)", aux->tipo, aux->prio);
        aux = aux->prox;

        if (aux) {
            printf(" ");
        }
    }
    
    return;
}