// WILSON BERTONCELLO JUNIOR
// GRR 20240430

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#include "entidades.h"

/* Funções que lidam com as entidades da simulação */

// Retorna um ponteiro para um novo Mundo
Mundo *inicializa_mundo () {
    // Alocando memória para o mundo
    Mundo *mundo = (Mundo *) malloc(sizeof(Mundo));

    if (!mundo) {
        fprintf(stderr, "Falha ao alocar memória para o mundo\n");
        return NULL;
    }    

    // Inicializando os heróis no mundo
    mundo->n_herois = (int) N_HEROIS;
    mundo->herois = (Heroi *) calloc(N_HEROIS, sizeof(Heroi));

    if (!mundo->herois) {
        fprintf(stderr, "Erro ao alocar memória para os heróis");
        return NULL;
    }

    // Inserindo os atributos iniciais de cada herói
    inicializa_herois(mundo);

    // Inicializando as bases no mundo
    mundo->n_bases = (int) N_BASES;
    mundo->bases = (Base *) calloc(N_BASES, sizeof(Base));

    if (!mundo->bases) {
        fprintf(stderr, "Erro ao alocar memória para as bases");
        return NULL;
    }

    inicializa_bases(mundo);

    // Inicializando as missões no mundo
    mundo->n_missoes = (int) N_MISSOES;
    mundo->missoes = (Missao *) calloc(N_MISSOES, sizeof(Missao));

    if (!mundo->missoes) {
        fprintf(stderr, "Erro ao alocar memória para as missões");
        return NULL;
    }

    // Inserindo os atributos iniciais de cada missão
    inicializa_missoes(mundo);

    // Inicializando os demais atributos do mundo
    mundo->n_habilidades = N_HABILIDADES;
    mundo->n_compostos_v = N_COMPOSTOS_V;
    mundo->tamanho.x = N_TAMANHO_MUNDO;
    mundo->tamanho.y = N_TAMANHO_MUNDO;
    mundo->relogio = T_INICIO;

    return mundo;
}

// Insere os atributos iniciais de cada herói
void inicializa_herois (Mundo *mundo) {
    for (int i = 0; i < N_HEROIS; i++) {
        // ID única do herói
        mundo->herois[i].id = i;

        // Atributos aleatórios do herói
        mundo->herois[i].habilidades = cjto_aleat((rand() % 3) + 1, N_HABILIDADES);    // Habilidades variam de 1 a 3
        mundo->herois[i].paciencia = rand() % 101;    // Paciência varia de 0 a 100
        mundo->herois[i].velocidade = (rand() % 4951) + 50;    // Velocidade varia de 50 a 5000

        // Outros atributos iniciais
        mundo->herois[i].vivo = true;
        mundo->herois[i].exp = 0;
        mundo->herois[i].base = -1;
    }
}

// Insere os atributos iniciais de cada base
void inicializa_bases (Mundo *mundo) {
    for (int i = 0; i < N_BASES; i++) {
        // ID única da base
        mundo->bases[i].id = i;

        // Atributos iniciais da base
        mundo->bases[i].missoes = 0;
        mundo->bases[i].tam_max_fila = 0;

        // Atributos aleatórios da base
        mundo->bases[i].lotacao = (rand() % 8) + 3;    // Varia de 3 a 10
        mundo->bases[i].presentes = cjto_cria(N_HEROIS);

        // Inicialização da fila para entrar na base
        mundo->bases[i].espera = fila_cria();

        // Localização aleatória da base
        mundo->bases[i].local.x = (rand() % N_TAMANHO_MUNDO + 1);
        mundo->bases[i].local.y = (rand() % N_TAMANHO_MUNDO + 1);
    }
}

// Insere os atributos iniciais de cada missão
void inicializa_missoes (Mundo *mundo) {
    for (int i = 0; i < N_MISSOES; i++) {
        // ID única da missão
        mundo->missoes[i].id = i;

        // Atributos iniciais
        mundo->missoes[i].cumprida = false;
        mundo->missoes[i].tentativas = 1;

        // Atributos aleatórios da missão
        mundo->missoes[i].habilidades = cjto_aleat((rand() % 5) + 6, N_HABILIDADES);
        mundo->missoes[i].local.x = (rand() % N_TAMANHO_MUNDO + 1);
        mundo->missoes[i].local.y = (rand() % N_TAMANHO_MUNDO + 1);
    }
}

// Recebe um ponteiro para o Mundo da simulação e destrói ele, liberando a memória
void destroi_mundo (Mundo *mundo) {
    // Liberando a memória dos heróis e de suas habilidades
    if (mundo->herois) {
        Heroi *herois_aux = mundo->herois;

        for (int i = 0; i < N_HEROIS; i++) {
            cjto_destroi(herois_aux[i].habilidades);
        }
        
        free(herois_aux);
        mundo->herois = NULL;
    }

    // Liberando a memória das bases e de seus presentes
    if (mundo->bases) {
        Base *bases_aux = mundo->bases;

        for (int i = 0; i < N_BASES; i++) {
            cjto_destroi(bases_aux[i].presentes);
            fila_destroi(bases_aux[i].espera);
        }

        free(bases_aux);
        mundo->bases = NULL;
    }

    // Liberando a memória das missões
    if (mundo->missoes) {
        Missao *missoes_aux = mundo->missoes;

        for (int i = 0; i < N_MISSOES; i++) {
            cjto_destroi(missoes_aux[i].habilidades);
        }

        free(missoes_aux);
    }

    // Liberando a memória do mundo
    free(mundo);

    return;
}

/*  Outras funções */

// Retorna um conjunto com a união de todas as habilidades dos heróis que estão na base
// id é o ID da base
 struct cjto_t *uniao_habs_base (Mundo *mundo, int id) {
     struct cjto_t *habilidades = cjto_cria(N_HABILIDADES);
     
     for (int i = 0; i < N_HEROIS; i++) {
         if (mundo->herois[i].vivo && cjto_pertence(mundo->bases[id].presentes, i)) {
             struct cjto_t *temp = habilidades;
             habilidades = cjto_uniao(habilidades, mundo->herois[i].habilidades);
             cjto_destroi(temp);        
         }
     }
 
     return habilidades;
}

// Calcula e retorna a distância entre o ponto 'a' e 'b'
double calcula_distancia (Coordenada a, Coordenada b) {
    double distancia = sqrt(
        pow((double) a.x - (double) b.x, 2) +
        pow((double) a.y - (double) b.y, 2));

    return distancia;
}