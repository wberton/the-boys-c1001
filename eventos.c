// WILSON BERTONCELLO JUNIOR
// GRR 20240430

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <limits.h>

#include "eventos.h"
#include "entidades.h"
#include "saida.h"

/* Eventos que acontecem durante a simulção. */

// Agenda os primeiros eventos para iniciar a simulação.
void ev_iniciais (Mundo *mundo, struct fprio_t *LEF) {
    // Agendando os eventos iniciais de cada herói
    for (int i = 0; i < N_HEROIS; i++) {
        // Sorteando uma base para o herói
        mundo->herois[i].base = rand() % N_BASES;    // De 0 até N_BASES - 1

        // Sorteando o tempo de chegada de cada herói
        int tempo_chegada = rand() % (60*24*3) + 1;    // De 0 até 4320

        // Cria e insere na LEF o evento CHEGA
        Evento *ev_chega = (Evento *) malloc(sizeof(Evento));

        if (!ev_chega) {
            fprintf(stderr, "Erro ao alocar memória para o evento CHEGA.\n");
            return;
        }

        // Preenchendo os dados do evento CHEGA
        ev_chega->tipo = chega;
        ev_chega->tempo = tempo_chegada;
        ev_chega->heroi = &mundo->herois[i];
        ev_chega->base = &mundo->bases[mundo->herois[i].base];
        ev_chega->missao = NULL;    // CHEGA não precisa de missão

        // Inserindo o evento CHEGA na LEF
        fprio_insere(LEF, ev_chega, chega, ev_chega->tempo);
    }

    // Agendando o início de cada missão
    for (int i = 0; i < N_MISSOES; i++) {
        // Sorteando o tempo de início de cada missão
        int tempo_missao = (rand() % T_FIM_DO_MUNDO) + 1;    // De 0 até T_FIM_DO_MUNDO

        // Cria e insere na LEF o evento MISSAO
        Evento *ev_missao = (Evento *) malloc(sizeof(Evento));

        if (!ev_missao) {
            fprintf(stderr, "Erro ao alocar memória para o evento MISSAO.\n");
            return;
        }

        // Preenchendo os dados do evento MISSAO
        ev_missao->tipo = prox_missao;
        ev_missao->tempo = tempo_missao;
        ev_missao->heroi = NULL;    // MISSAO não precisa de herói
        ev_missao->base = NULL;    // MISSAO não precisa de base
        ev_missao->missao = &mundo->missoes[i];

        // Inserindo o evento MISSAO na LEF
        fprio_insere(LEF, ev_missao, prox_missao, ev_missao->tempo);
    }

    // Agendando o fim do mundo
    // Cria e insere na LEF o evento FIM
    Evento *ev_fim = (Evento *) malloc(sizeof(Evento));

    if (!ev_fim) {
        fprintf(stderr, "Erro ao alocar memória para o evento FIM.\n");
        return;
    }

    // Preenchendo os dados do evento FIM
    ev_fim->tipo = fim;
    ev_fim->tempo = T_FIM_DO_MUNDO;
    ev_fim->heroi = NULL;    // FIM não precisa de herói
    ev_fim->base = NULL;    // FIM não precisa de base
    ev_fim->missao = NULL;    // FIM não precisa de missão

    // Inserindo o evento FIM na LEF
    fprio_insere(LEF, ev_fim, fim, ev_fim->tempo);

    return;
}

/* Evento CHEGA */
// Representa um herói chegando em uma base no instante tempo. Ao chegar,
// o herói analisa o tamanho da fila e decide se espera para entrar ou desiste.
void ev_chega (int tempo, Heroi *heroi, Base *base, struct fprio_t *LEF) {
    if (heroi->vivo) {
        // Atualizando a base do herói
        heroi->base = base->id;

        // Decidindo se o herói espera ou não
        bool h_espera;

        // Se há vagas na base e se a fila de espera estiver vazia
        if (cjto_card(base->presentes) < base->lotacao && fila_tamanho(base->espera) == 0) {
            h_espera = true;
        } else {
            h_espera = (heroi->paciencia > (10 * fila_tamanho(base->espera)));
        }

        // Se o herói espera, cria e insere na LEF o evento ESPERA
        if (h_espera) {
            Evento *ev_espera = (Evento *) malloc(sizeof(Evento));

            if (!ev_espera) {
                fprintf(stderr, "Erro ao alocar memória para o evento ESPERA.\n");
                return;
            }

            // Preenchendo os dados do evento ESPERA
            ev_espera->tipo = espera;
            ev_espera->tempo = tempo;
            ev_espera->heroi = heroi;
            ev_espera->base = base;
            ev_espera->missao = NULL;    // ESPERA não precisa de missão

            // Inserindo o evento ESPERA na LEF
            fprio_insere(LEF, ev_espera, espera, ev_espera->tempo);

            // Imprimindo a mensagem no log
            imprime_chega(tempo, heroi, base, h_espera);

            return;
        }

        // Se o herói desiste, cria e insere na LEF o evento DESISTE
        Evento *ev_desiste = (Evento *) malloc(sizeof(Evento));

        if (!ev_desiste) {
            fprintf(stderr, "Erro ao alocar memória para o evento DESISTE.\n");
            return;
        }

        // Preenchendo os dados do evento DESISTE
        ev_desiste->tipo = desiste;
        ev_desiste->tempo = tempo;
        ev_desiste->heroi = heroi;
        ev_desiste->base = base;
        ev_desiste->missao = NULL;    // DESISTE não precisa de missão

        // Inserindo o evento DESISTE na LEF
        fprio_insere(LEF, ev_desiste, desiste, ev_desiste->tempo);

        // Imprimindo a mensagem no log
        imprime_chega(tempo, heroi, base, h_espera);

        return;
    }
}

/* Evento ESPERA */
// O herói entra na fila de espera da base. Assim que heroi entrar na fila, o
// porteiro da base deve ser avisado para verificar a fila.
void ev_espera (int tempo, Heroi *heroi, Base *base, struct fprio_t *LEF) {
    if (heroi->vivo) {
        // Insere o herói no final da fila da base
        fila_insere(base->espera, heroi);

        // Verificando e guardando o tamanho da fila caso tenha sido o maior
        if (base->tam_max_fila < fila_tamanho(base->espera)) {
            base->tam_max_fila = fila_tamanho(base->espera);
        }

        // Cria e insere na LEF o evento AVISA
        Evento *ev_avisa = (Evento *) malloc(sizeof(Evento));

        if (!ev_avisa) {
            fprintf(stderr, "Erro ao alocar memoria para o evento AVISA.\n");
            return;
        }

        // Preenchendo os dados do evento AVISA
        ev_avisa->tipo = avisa;
        ev_avisa->tempo = tempo;
        ev_avisa->base = base;
        ev_avisa->heroi = NULL;    //  AVISA não precisa de herói
        ev_avisa->missao = NULL;    //  AVISA não precisa de missão

        // Inserindo o evento AVISA na LEF
        fprio_insere(LEF, ev_avisa, avisa, ev_avisa->tempo);

        // Imprimindo a mensagem no log
        imprime_espera(tempo, heroi, base);

        return;
    }
}

/* Evento DESISTE */
// O herói desiste de entrar na base, escolhe uma base aleatória e viaja para lá.
void ev_desiste (int tempo, Heroi *heroi, Base *base, Mundo *mundo, struct fprio_t *LEF) {
    if (heroi->vivo) {
        // Sorteando uma base diferente da atual para o herói
        int base_destino;

        do {
            base_destino = rand() % N_BASES;
        } while (base_destino == base->id);

        // Cria e insere na LEF o evento VIAJA
        Evento *ev_viaja = (Evento *) malloc(sizeof(Evento));

        if (!ev_viaja) {
            fprintf(stderr, "Erro ao alocar memória para o evento VIAJA.\n");
            return;
        }

        // Preenchendo os dados do evento VIAJA
        ev_viaja->tipo = viaja;
        ev_viaja->tempo = tempo;
        ev_viaja->heroi = heroi;
        ev_viaja->base = &mundo->bases[base_destino];
        ev_viaja->missao = NULL;    // VIAJA não precisa de missão

        // Inserindo o evento VIAJA na LEF
        fprio_insere(LEF, ev_viaja, viaja, ev_viaja->tempo);

        // Imprimindo a mensagem no log
        imprime_desiste(tempo, heroi, base);

        return;
    }
}

/* Evento AVISA */
// O porteiro da base trata a fila de espera.
void ev_avisa (int tempo, Base *base, struct fprio_t *LEF) {
    // Imprimindo mensagem inicial no log
    imprime_avisa(tempo, NULL, base, 0);

    // Enquanto houver vaga na base e houver heróis na fila
    while (cjto_card(base->presentes) < base->lotacao && fila_tamanho(base->espera) != 0) {
        // Retira o primeiro herói da fila
        Heroi *heroi_aux = fila_retira(base->espera);

        // Insere o herói no conjunto de heróis presentes
        cjto_insere(base->presentes, heroi_aux->id);

        // Atualiza a base do herói
        heroi_aux->base = base->id;

        // Cria e insere na LEF o evento ENTRA
        Evento *ev_entra = (Evento *) malloc(sizeof(Evento));
        
        if (!ev_entra) {
            fprintf(stderr, "Erro ao alocar memória para o evento ENTRA.\n");
            return;
        }

        // Preenchendo os dados do evento ENTRA
        ev_entra->tipo = entra;
        ev_entra->tempo = tempo;
        ev_entra->heroi = heroi_aux;
        ev_entra->base = base;
        ev_entra->missao = NULL;    // ENTRA não precisa de missão

        // Inserindo o evento ENTRA na LEF
        fprio_insere(LEF, ev_entra, entra, ev_entra->tempo);

        // Imprimindo a mensagem no log
        imprime_avisa(tempo, heroi_aux, base, 1);
    }
}

/* Evento ENTRA */
// O herói entra na base. Ao entrar, o herói decide quanto tempo vai ficar e
// agenda sua saída.
void ev_entra (int tempo, Heroi *heroi, Base *base, struct fprio_t *LEF) {
    if (heroi->vivo) {
        int TPB;  // Tempo de permanência na base
        TPB = 15 + (heroi->paciencia * ((rand() % 20) + 1));

        // Cria e insere na LEF o evento SAI
        Evento *ev_sai = (Evento *) malloc(sizeof(Evento));

        if (!ev_sai) {
            fprintf(stderr, "Erro ao alocar memória para o evento SAI.\n");
            return;
        }

        // Preenchendo os dados do evento SAI
        ev_sai->tipo = sai;
        ev_sai->tempo = tempo + TPB;
        ev_sai->heroi = heroi;
        ev_sai->base = base;
        ev_sai->missao = NULL;    // SAI não precisa de missão

        // Inserindo o evento SAI na LEF
        fprio_insere(LEF, ev_sai, sai, ev_sai->tempo);

        // Imprimindo a mensagem no log
        imprime_entra(tempo, ev_sai->tempo, heroi, base);
    }
}

/* Evento SAI */
// O herói sai da base. Ao sair, escolhe uma base de destino para viajar;
// o porteiro de base é avisado, pois uma vaga foi liberada.
void ev_sai (int tempo, Heroi *heroi, Base *base, Mundo *mundo, struct fprio_t *LEF) {
    if (heroi->vivo) {
        // Retira o herói do conjunto de heróis presentes
        cjto_retira(base->presentes, heroi->id);

        // Sorteando uma base aleatória para o herói
        int base_destino = rand() % N_BASES;

        // Cria e insere na LEF o evento VIAJA
        Evento *ev_viaja = (Evento *) malloc(sizeof(Evento));

        if (!ev_viaja) {
            fprintf(stderr, "Erro ao alocar memória para o evento VIAJA.\n");
            return;
        }

        // Preenchendo os dados do evento VIAJA
        ev_viaja->tipo = viaja;
        ev_viaja->tempo = tempo;
        ev_viaja->heroi = heroi;
        ev_viaja->base = &mundo->bases[base_destino];
        ev_viaja->missao = NULL;    // VIAJA não precisa de missão

        // Inserindo o evento VIAJA na LEF
        fprio_insere(LEF, ev_viaja, viaja, ev_viaja->tempo);

        // Cria e insere na LEF o evento AVISA
        Evento *ev_avisa = (Evento *) malloc(sizeof(Evento));

        if (!ev_avisa) {
            fprintf(stderr, "Erro ao alocar memoria para o evento AVISA.\n");
            return;
        }

        // Preenchendo os dados do evento AVISA
        ev_avisa->tipo = avisa;
        ev_avisa->tempo = tempo;
        ev_avisa->base = base;
        ev_avisa->heroi = NULL;    //  AVISA não precisa de herói
        ev_avisa->missao = NULL;    //  AVISA não precisa de missão

        // Inserindo o evento AVISA na LEF
        fprio_insere(LEF, ev_avisa, avisa, ev_avisa->tempo);

        // Imprimindo a mensagem no log
        imprime_sai(tempo, heroi, base);
    }
}

/* Evento VIAJA */
// O herói se desloca para uma base aleatória (que pode ser a mesma onde já está). 
void ev_viaja (int tempo, Heroi *heroi, Base *base_destino, Mundo *mundo, struct fprio_t *LEF) {
    if (heroi->vivo) {
        // Calculando a distância entre a base atual e a base de destino
        double distancia = calcula_distancia(mundo->bases[heroi->base].local, base_destino->local);

        // Calculando a duração da viagem
        double duracao = (distancia / (double) heroi->velocidade);

        // Cria e insere na LEF o evento CHEGA
        Evento *ev_chega = (Evento *) malloc(sizeof(Evento));

        if (!ev_chega) {
            fprintf(stderr, "Erro ao alocar memória para o evento CHEGA.\n");
            return;
        }

        // Preenchendo os dados do evento CHEGA
        ev_chega->tipo = chega;
        ev_chega->tempo = (tempo + (int) round(duracao));
        ev_chega->heroi = heroi;
        ev_chega->base = base_destino;
        ev_chega->missao = NULL;    // CHEGA não precisa de missão

        // Inserindo o evento CHEGA na LEF
        fprio_insere(LEF, ev_chega, chega, ev_chega->tempo);

        // Imprimindo a mensagem no log
        imprime_viaja(tempo, ev_chega->tempo, heroi, &mundo->bases[heroi->base], base_destino);
    }
}

/* Evento MORRE */
// O herói morre no instante tempo.
void ev_morre (int tempo, Heroi *heroi, Base *base, Missao *missao, struct fprio_t *LEF) {
    if (heroi->vivo) {
        // Retira o herói do conjunto de heróis presentes
        cjto_retira(base->presentes, heroi->id);

        // Mudando o status do herói para morto
        heroi->vivo = false;

        // Cria e insere na LEF o evento AVISA
        Evento *ev_avisa = (Evento *) malloc(sizeof(Evento));

        if (!ev_avisa) {
            fprintf(stderr, "Erro ao alocar memoria para o evento AVISA.\n");
            return;
        }

        // Preenchendo os dados do evento AVISA
        ev_avisa->tipo = avisa;
        ev_avisa->tempo = tempo;
        ev_avisa->base = base;
        ev_avisa->heroi = NULL;    //  AVISA não precisa de herói
        ev_avisa->missao = NULL;    //  AVISA não precisa de missão

        // Inserindo o evento AVISA na LEF
        fprio_insere(LEF, ev_avisa, avisa, ev_avisa->tempo);

        // Imprimindo a mensagem no log
        imprime_morre(tempo, heroi, missao);
    }
}

/* Evento MISSÃO */
// Uma missão missao é disparada no instante tempo:
// • Uma equipe está apta para a missão se a união das habilidades de seus
//   heróis contém as habilidades requeridas pela missão.
// • Deve ser escolhida para a missão a equipe da base mais próxima ao local
//   da missão e que esteja apta para ela.
// • Ao completar uma missão, os heróis da equipe escolhida ganham pontos
//   de experiência.
// • Se nenhuma equipe estiver apta para a missão, é possível que o herói mais
//   experiente da base mais próxima utilize um Composto V, se disponível.
// • O Composto V fará com que ele consiga todas as habilidades necessárias, contudo
//   após a utilização do Composto V, o herói morre.
// • Se uma missão não puder ser completada, ela é marcada como “IMPOSSÍVEL” e adiada 24 horas.
void ev_missao (int tempo, Missao *missao, Mundo *mundo, struct fprio_t *LEF) {
    // Declarando variáveis que serão usadas
    Base *base_mais_proxima = NULL;
    double menor_distancia = INFINITY;

    // Imprimindo mensagem inicial no log
    imprime_missao(tempo, NULL, NULL, NULL, missao, 0);

    // Tentando encontrar a base mais próxima com as habilidades para concluir a missão
    for (int i = 0; i < N_BASES; i++) {
        Base *base = &mundo->bases[i];

        // Impressão de mensagem de depuração da lógica de escolha da bases
        imprime_missao_dep(tempo, mundo, base->id, missao->id);

        // Criando um conjunto com as habilidades da base atual
        struct cjto_t *habilidades_base = uniao_habs_base(mundo, base->id);

        // Verificando se a base possui as habilidades para a missão
        if (cjto_contem(habilidades_base, missao->habilidades)) {
            // Calculando a distância entre a base e a missão
            double distancia = calcula_distancia(base->local, missao->local);

            // Caso encontre duas bases, mantém a mais próxima
            if (distancia < menor_distancia) {
                menor_distancia = distancia;
                base_mais_proxima = base;
            }
        }

        cjto_destroi(habilidades_base);    // Destruir o conjunto para evitar vazamento de memória
    }

    // Se a base mais próxima com habilidades foi encontrada
    if (base_mais_proxima) {
        base_mais_proxima->missoes++;
        missao->cumprida = true;

        // Aumentando a experiência dos heróis da base que cumpriu a missão
        for (int j = 0; j < N_HEROIS; j++) {
            if (cjto_pertence(base_mais_proxima->presentes, j)) {
                mundo->herois[j].exp++;
            }
        }

        // Imprimindo a mensagem no log
        imprime_missao(tempo, mundo, NULL, base_mais_proxima, missao, 1);

        return;
    }

    // Se a base com habilidades não for encontrada, procura a base mais próxima, independente das habilidades
    base_mais_proxima = NULL;
    menor_distancia = INFINITY;

    for (int i = 0; i < N_BASES; i++) {
        Base *base = &mundo->bases[i];

        double distancia = calcula_distancia(base->local, missao->local);

        if (cjto_card(mundo->bases[i].presentes) && distancia < menor_distancia) {
            menor_distancia = distancia;
            base_mais_proxima = base;
        }
    }

    // Se há Compostos V e se a condição de uso se aplica, mata o herói mais experiente
    if (mundo->n_compostos_v > 0 && (tempo % 2500 == 0)) {
        mundo->n_compostos_v--;
        base_mais_proxima->missoes++;
        missao->cumprida = true;
        
        // Procurando herói com maior experiência na base            
        Heroi *h_mais_experiente = NULL;
        int exp_aux = INT_MIN;

        for (int i = 0; i < N_HEROIS; i++) {
            if (cjto_pertence(base_mais_proxima->presentes, i)) {
                if (mundo->herois[i].exp > exp_aux) {
                    h_mais_experiente = &mundo->herois[i];
                    exp_aux = h_mais_experiente->exp;
                }
            }
        }

        // Cria e insere na LEF o evento MORRE para o herói mais experiente
        if (h_mais_experiente) {
            Evento *ev_morre = (Evento *) malloc(sizeof(Evento));

            if (!ev_morre) {
                fprintf(stderr, "Erro ao alocar memória para o evento MORRE.\n");
                return;
            }

            // Preenchendo os dados do evento MORRE
            ev_morre->tipo = morre;
            ev_morre->tempo = tempo;
            ev_morre->heroi = h_mais_experiente;
            ev_morre->base = base_mais_proxima;
            ev_morre->missao = missao;

            // Inserindo o evento MORRE na LEF
            fprio_insere(LEF, ev_morre, morre, ev_morre->tempo);

            // Atualiza a experiência dos heróis na base mais próxima
            for (int i = 0; i < N_HEROIS; i++) {
                if (cjto_pertence(base_mais_proxima->presentes, i)) {
                    mundo->herois[i].exp++;
                }
            }

            // Imprimindo a mensagem no log
            imprime_missao(tempo, NULL, h_mais_experiente, base_mais_proxima, missao, 2);
        }
    } else {    // Caso contrário, a missão é marcada para o dia seguinte
        missao->tentativas++;

        Evento *ev_missao = (Evento *) malloc(sizeof(Evento));

        if (!ev_missao) {
            fprintf(stderr, "Erro ao alocar memória para o evento MISSÃO.\n");
            return;
        }

        // Preenchendo os dados do evento MISSÃO
        ev_missao->tipo = prox_missao;
        ev_missao->tempo = tempo + (24*60);
        ev_missao->heroi = NULL;    // MISSÃO não precisa de herói
        ev_missao->base = NULL;    // MISSÃO não precisa de base
        ev_missao->missao = missao;    

        // Inserindo o evento MISSÃO na LEF
        fprio_insere(LEF, ev_missao, prox_missao, ev_missao->tempo);

        // Imprimindo a mensagem no log
        imprime_missao(tempo, NULL, NULL, NULL, missao, 3);
    }
    
    return;
}

/* Evento FIM */
// Encerra a simulação no instante tempo.
void ev_fim (int tempo, int total_eventos, Mundo *mundo) {
    printf("%6d: FIM\n\n", tempo);
    
    imprime_herois(mundo);
    imprime_bases(mundo);
    
    printf("EVENTOS TRATADOS: %d\n", total_eventos);

    imprime_missoes(mundo);
    imprime_tentativas(mundo);
    imprime_mortalidade(mundo);

    return;
}