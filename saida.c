// WILSON BERTONCELLO JUNIOR
// GRR 20240430

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <limits.h>

#include "conjunto.h"
#include "saida.h"

/* Saídas das missões no log */

// Função que imprime a saída do Evento CHEGA.
// Recebe como parâmetro adicional decisão do herói espera, que é tomada em ev_chega();.
void imprime_chega (int tempo, Heroi *heroi, Base *base, bool espera) {
    printf("%6d: CHEGA  HEROI %2d BASE %d (%2d/%2d) ",
    tempo, heroi->id, base->id, cjto_card(base->presentes), base->lotacao);
 
    if (espera) {
        printf("ESPERA\n");
    } else {
        printf("DESISTE\n");
    }

    return;
}

// Função que imprime a saída do Evento ESPERA.
void imprime_espera (int tempo, Heroi *heroi, Base *base) {
    printf("%6d: ESPERA HEROI %2d BASE %d (%2d)\n",
    tempo, heroi->id, base->id, fila_tamanho(base->espera));
    
    return;
}

// Função que imprime a saída do Evento DEISTE.
void imprime_desiste (int tempo, Heroi *heroi, Base *base) {
    printf("%6d: DESIST HEROI %2d BASE %d\n",
    tempo, heroi->id, base->id);

    return;
}

// Função que imprime a saída do Evento AVISA.
// Recebe como parâmetro adicional o modificador de saída, que
// permite dar output nas mensagens diferentes com a mesma função.
// • Caso 0: Mensagem inicial, antes do porteiro admitir novos heróis.
// • Caso 1: Mensagem final, com o porteiro admitindo os heróis.
void imprime_avisa (int tempo, Heroi *heroi, Base *base, int mod) {
    // Switch para poder dar output em mensagens diferentes com a mesma função
    switch (mod) {
        case 0:
            printf("%6d: AVISA  PORTEIRO BASE %d (%2d/%2d) FILA [ ",
            tempo, base->id, cjto_card(base->presentes), base->lotacao);

            fila_imprime(base->espera);

            printf(" ]\n");

            break;
        
        case 1:
            printf("%6d: AVISA  PORTEIRO BASE %d ADMITE %2d\n",
            tempo, base->id, heroi->id);

            break;

        default:
            fprintf(stderr, "Erro, opção inválida.\n");
            break;
    }

    return;
}

// Função que imprime a saída do Evento ENTRA.
// Recebe como parâmetro adicional o instante de saída do herói da base, que é calculado em ev_entra();.
void imprime_entra (int tempo, int saida, Heroi *heroi, Base *base) {
    printf("%6d: ENTRA  HEROI %2d BASE %d (%2d/%2d) SAI %d\n",
    tempo, heroi->id, base->id, cjto_card(base->presentes), base->lotacao, saida);
}

// Função que imprime a saída do Evento SAI.
void imprime_sai (int tempo, Heroi *heroi, Base *base) {
    printf("%6d: SAI    HEROI %2d BASE %d (%2d/%2d)\n",
    tempo, heroi->id, base->id, cjto_card(base->presentes), base->lotacao);
}

// Função que imprime a saída do Evento VIAJA.
// Recebe como parâmetro as bases atual e de destino.
// Recebe como parametro adicional o instante de chegada do herói na próxima base.
void imprime_viaja (int tempo, int chega, Heroi *heroi, Base *base_atual, Base *base_dest) {
    double distancia = calcula_distancia(base_atual->local, base_dest->local);

    printf("%6d: VIAJA  HEROI %2d BASE %d BASE %d DIST %ld VEL %d CHEGA %d\n",
    tempo, heroi->id, base_atual->id, base_dest->id, (long int) distancia, heroi->velocidade, chega);
}

// Função que imprime a saída do Evento MORRE.
// Recebe como parâmetro adicional a missão que foi cumprida com o sacrifício do herói.
void imprime_morre (int tempo, Heroi *heroi, Missao *missao) {
    printf("%6d: MORRE HEROI %2d MISSAO %d\n",
    tempo, heroi->id, missao->id);
}

/* Funções que imprimem a saída do Evento MISSÃO */

// Função principal
// Recebe como parâmetro adicional o modificador de saída.
// • Caso 0: Mensagem inicial.
// • Caso 1: Mensagem final, caso missão tenha sido cumprida com as habilidades.
// • Caso 2: Mensagem final, caso missão tenha sido cumprida com Composto V.
// • Caso 3: Mensagem final, caso missão não tenha sido cumprida.
void imprime_missao (int tempo, Mundo *mundo, Heroi *heroi, Base *base, Missao *missao, int mod) {
    // Switch para poder dar output em mensagens diferentes com a mesma função
    switch (mod) {
        case 0:
            printf("%6d: MISSAO %d TENT %d habs REQ: [ ",
            tempo, missao->id, missao->tentativas);

            cjto_imprime(missao->habilidades);

            printf(" ]\n");            

            break;
        
        case 1:
            printf("%6d: MISSAO %d CUMPRIDA BASE %d HABS: [ ",
            tempo, missao->id, base->id);

            // Criando um conjunto para unir todas as habilidades
            struct cjto_t *habilidades_base = uniao_habs_base(mundo, base->id);

            cjto_imprime(habilidades_base);

            cjto_destroi(habilidades_base);

            printf(" ]\n");

            break;

        case 2:
            printf("%6d: MISSAO %d CUMPRIDA BASE %d HEROI %2d TOMOU COMPOSTO V\n",
            tempo, missao->id, base->id, heroi->id);

            break;

        case 3:
            printf("%6d: MISSAO %d IMPOSSIVEL\n",
            tempo, missao->id);

            break;

        default:
            fprintf(stderr, "Erro, opção inválida.\n");

            break;
    }

    return;
}

// Função de depuração
// Recebe como parâmetros adicionais o ID da base e o ID da missão.
void imprime_missao_dep (int tempo, Mundo *mundo, int id_base, int id_missao) {
    // Calculando a distância entre a base e a missão
    double distancia = calcula_distancia(mundo->bases[id_base].local, mundo->missoes[id_missao].local);

    printf("%6d: MISSAO %d BASE %d DIST %d HEROIS [ ",
    tempo, mundo->missoes[id_missao].id, mundo->bases[id_base].id, (int) round(distancia));

    cjto_imprime(mundo->bases[id_base].presentes);
             
    printf(" ]\n");

    for (int i = 0; i < N_HEROIS; i++) {
        if (mundo->herois[i].vivo && cjto_pertence(mundo->bases[id_base].presentes, i)) {
            printf("%6d: MISSAO %d HABS HEROI %2d: [ ", tempo, id_missao, i);

            cjto_imprime(mundo->herois[i].habilidades);

            printf(" ]\n");
        }   
    }

    printf("%6d: MISSAO %d UNIAO HAB BASE %d: [ ", tempo, id_missao, id_base);

    struct cjto_t *habilidades = uniao_habs_base(mundo, id_base);

    cjto_imprime(habilidades);

    cjto_destroi(habilidades);

    printf(" ]\n");

    return;
}


/* Funções de saída das estatísticas finais */

// Imprime para cada herói do mundo: sua ID, se estão vivos, sua paciência, velocidade e habilidades.
void imprime_herois (Mundo *mundo) {
    for (int i = 0; i < N_HEROIS; i++) {
        printf("HEROI %2d ", mundo->herois[i].id);

        if (mundo->herois[i].vivo) {
            printf("VIVO  ");
        } else {
            printf("MORTO ");
        }

        printf("PAC %3d VEL %4d EXP %4d HABS [ ",
        mundo->herois[i].paciencia, mundo->herois[i].velocidade, mundo->herois[i].exp);

        cjto_imprime(mundo->herois[i].habilidades);

        printf(" ]\n");
    }

    printf("\n");
    
    return;
}

// Imprime para cada base do mundo: sua ID, lotação, o tamanho máximo que a fila atingiu e número de missões participadas.
void imprime_bases (Mundo *mundo) {
    for (int i = 0; i < N_BASES; i++) {
        printf("BASE %d LOT %2d FILA MAX %2d MISSOES %d\n",
        i, mundo->bases[i].lotacao, mundo->bases[i].tam_max_fila, mundo->bases[i].missoes);
    }

    printf("\n");

    return;
}

// Imprime quantas missões foram cumpridas, quantas não foram, e calcula e imprime o percentual de conclusão.
void imprime_missoes (Mundo *mundo) {
    int cumpridas = 0;
    int missoes_total = N_MISSOES;

    for (int i = 0; i < missoes_total; i++) {
        if (mundo->missoes[i].cumprida) {
            cumpridas++;
        }
    }

    double taxa = ((double) cumpridas / (double) missoes_total) * 100.0;
        
    printf("MISSOES CUMPRIDAS: %d/%d (%.1f%%)\n", cumpridas, missoes_total, taxa);

    return;
}

// Imprime a média de tentativas de todas as missões da simulação.
void imprime_tentativas(Mundo *mundo) {
    int menor = INT_MAX;
    int maior = INT_MIN;
    int soma = 0;

    // Calculando a média de tentativas e armazenando a quantidade menor e maior
    for (int i = 0; i < N_MISSOES; i++) {
        int tentativas = mundo->missoes[i].tentativas;

        if (tentativas < menor) {
            menor = tentativas;
        }

        if (tentativas > maior) {
            maior = tentativas;
        }

        soma += tentativas;
    }

    double n_missoes = N_MISSOES;
    double media = (double) soma / n_missoes;

    printf("TENTATIVAS/MISSAO: MIN %d, MAX %d, MEDIA %.1f\n",
    menor, maior, media);

    return;
}

// Calcula e imprime a taxa de mortalidade dos heróis do mundo.
void imprime_mortalidade (Mundo *mundo) {
    int mortos = 0;
    int herois_total = N_HEROIS;

    for (int i = 0; i < N_HEROIS; i++) {
        if (!mundo->herois[i].vivo) {
            mortos++;
        }
    }

    double taxa = ((double) mortos / (double) herois_total) * 100.0;

    printf("TAXA MORTALIDADE: (%.1f%%)\n", taxa);

    return;
}