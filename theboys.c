// WILSON BERTONCELLO JUNIOR
// GRR 20240430

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "conjunto.h"
#include "fila.h"
#include "fprio.h"

#include "entidades.h"
#include "eventos.h"
#include "saida.h"

int main () {
    // Semente randômica
    srand(time(NULL));

    // Criando e inicializando o mundo
    Mundo *mundo = inicializa_mundo();

    // Criando a Lista de Eventos Futuros (LEF)
    struct fprio_t *LEF = fprio_cria();

    // Agendando os eventos iniciais e o fim
    ev_iniciais (mundo, LEF);

    // Declarando as variáveis usadas pela simulação
    long int total_eventos = 0;
    int tipo_evento = 0, tempo_evento = 0;
    Evento *evento = NULL;

    // Loop principal da simulação
    while (mundo->relogio < T_FIM_DO_MUNDO && tipo_evento != fim) {
        // Retira o primeiro evento da LEF
        evento = fprio_retira(LEF, &tipo_evento, &tempo_evento);

        // Atualizando o relógio do mundo
        mundo->relogio = tempo_evento;

        // Executa o evento
        switch (tipo_evento) {
            case chega:
                ev_chega(tempo_evento, evento->heroi, evento->base, LEF);

                break;

            case espera:
                ev_espera(tempo_evento, evento->heroi, evento->base, LEF);

                break;

            case desiste:
                ev_desiste(tempo_evento, evento->heroi, evento->base, mundo, LEF);

                break;

            case avisa:
                ev_avisa(tempo_evento, evento->base, LEF);

                break;

            case entra:
                ev_entra(tempo_evento, evento->heroi, evento->base, LEF);

                break;

            case sai:
                ev_sai(tempo_evento, evento->heroi, evento->base, mundo, LEF);

                break;

            case viaja:
                ev_viaja(tempo_evento, evento->heroi, evento->base, mundo, LEF);

                break;

            case morre:
                ev_morre(tempo_evento, evento->heroi, evento->base, evento->missao, LEF);

                break;

            case prox_missao:
                ev_missao(tempo_evento, evento->missao, mundo, LEF);

                break;

            case fim:
                // Incluindo o Evento FIM na contagem de eventos
                total_eventos++;

                ev_fim(tempo_evento, total_eventos, mundo);

                break;

            default:
                fprintf(stderr, "Erro, evento inválido.\n");

                break;
        }

        // Libera a memória do evento
        free(evento);

        // Incrementa o total de eventos
        total_eventos++;
    }

    // Destruindo e liberando a memória do mundo
    destroi_mundo(mundo);

    // Liberando a memória da LEF
    fprio_destroi(LEF);

    return 0;
}