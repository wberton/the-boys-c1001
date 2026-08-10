// WILSON BERTONCELLO JUNIOR
// GRR 20240430

#ifndef ENTIDADES
#define ENTIDADES

#include "conjunto.h"
#include "fila.h"

/* Defines de controle */

#define T_INICIO 0
#define T_FIM_DO_MUNDO 525600
#define N_TAMANHO_MUNDO 20000
#define N_HABILIDADES 10
#define N_HEROIS N_HABILIDADES * 5
#define N_BASES N_HEROIS / 5
#define N_MISSOES T_FIM_DO_MUNDO / 100
#define N_COMPOSTOS_V N_HABILIDADES * 3

/* Definindo as estruturas e entidades do mundo */

typedef struct {
    int x;
    int y;
} Coordenada;

typedef struct {
    int id;
    struct cjto_t *habilidades;
    int paciencia;
    int velocidade;
    int exp;
    int base;
    bool vivo;
} Heroi;

typedef struct {
    int id;
    int lotacao;
    int missoes;
    struct cjto_t *presentes;
    struct fila_t *espera;
    int tam_max_fila;
    Coordenada local;
} Base;

typedef struct {
    int id;
    struct cjto_t *habilidades;
    Coordenada local;
    int tentativas;
    bool cumprida;
} Missao;

typedef enum {
    chega,
    espera,
    desiste,
    avisa,
    entra,
    sai,
    viaja,
    morre,
    prox_missao,
    fim,
} TipoEvento;

typedef struct {
    TipoEvento tipo;
    int tempo;
    Heroi *heroi;
    Base *base;
    Missao *missao;
} Evento;

typedef struct {
    int n_herois;
    Heroi *herois;    // Vetor de todos os heróis
    int n_bases;
    Base *bases;    // Vetor de todas as bases
    int n_missoes;
    Missao *missoes;    // Vetor de todas as missões
    int n_habilidades;
    int n_compostos_v;
    Coordenada tamanho;
    int relogio;
} Mundo;


/* Funções que lidam com as entidades da simulação */

// Retorna um ponteiro para um novo Mundo
Mundo *inicializa_mundo ();

// Insere os atributos iniciais de cada herói
void inicializa_herois (Mundo *mundo);

// Insere os atributos iniciais de cada base
void inicializa_bases (Mundo *mundo);

// Insere os atributos iniciais de cada missão
void inicializa_missoes (Mundo *mundo);

// Recebe um ponteiro para o Mundo da simulação e destrói ele, liberando a memória
void destroi_mundo(Mundo *mundo);

/*  Outras funções */

// Retorna um conjunto com a união de todas as habilidades dos heróis que estão na base
// id é o ID da base
struct cjto_t *uniao_habs_base (Mundo *mundo, int id);

// Calcula e retorna a distância entre o ponto 'a' e 'b'
double calcula_distancia (Coordenada a, Coordenada b);

#endif