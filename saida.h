// WILSON BERTONCELLO JUNIOR
// GRR 20240430

#ifndef SAIDA
#define SAIDA

#include "entidades.h"
#include "fprio.h"

/* Saídas das missões no log */

// Função que imprime a saída do Evento CHEGA.
// Recebe como parâmetro adicional decisão do herói espera, que é tomada em ev_chega();.
void imprime_chega (int tempo, Heroi *heroi, Base *base, bool espera);

// Função que imprime a saída do Evento ESPERA.
void imprime_espera (int tempo, Heroi *heroi, Base *base);

// Função que imprime a saída do Evento DEISTE.
void imprime_desiste (int tempo, Heroi *heroi, Base *base);

// Função que imprime a saída do Evento AVISA.
// Recebe como parâmetro adicional o modificador de saída, que
// permite dar output em mensagens diferentes com a mesma função.
// • Caso 0: Mensagem inicial, antes do porteiro admitir novos heróis.
// • Caso 1: Mensagem final, com o porteiro admitindo os heróis.
void imprime_avisa (int tempo, Heroi *heroi, Base *base, int mod);

// Função que imprime a saída do Evento ENTRA.
// Recebe como parâmetro adicional o instante de saída do herói da base, que é calculado em ev_entra();.
void imprime_entra (int tempo, int saida, Heroi *heroi, Base *base);

// Função que imprime a saída do Evento SAI.
void imprime_sai (int tempo, Heroi *heroi, Base *base);

// Função que imprime a saída do Evento VIAJA.
// Recebe como parâmetro as bases atual e de destino.
// Recebe como parametro adicional o instante de chegada do herói na próxima base.
void imprime_viaja (int tempo, int chega, Heroi *heroi, Base *base_atual, Base *base_dest);

// Função que imprime a saída do Evento MORRE.
// Recebe como parâmetro adicional a missão que foi cumprida com o sacrifício do herói.
void imprime_morre (int tempo, Heroi *heroi, Missao *missao);

/* Funções que imprimem a saída do Evento MISSÃO */

// Função principal
// Recebe como parâmetro adicional o modificador de saída.
// • Caso 0: Mensagem inicial.
// • Caso 1: Mensagem final, caso missão tenha sido cumprida com as habilidades.
// • Caso 2: Mensagem final, caso missão tenha sido cumprida com Composto V.
// • Caso 3: Mensagem final, caso missão não tenha sido cumprida.
void imprime_missao (int tempo, Mundo *mundo, Heroi *heroi, Base *base, Missao *missao, int mod);

// Função de depuração
// Recebe como parâmetros adicionais o ID da base e o ID da missão.
void imprime_missao_dep (int tempo, Mundo *mundo, int id_base, int id_missao);

/* Funções de saída das estatísticas finais */

// Imprime para cada herói do mundo: sua ID, se estão vivos, sua paciência, velocidade e habilidades.
void imprime_herois (Mundo *mundo);

// Imprime para cada base do mundo: sua ID, lotação, o tamanho máximo que a fila atingiu e número de missões participadas.
void imprime_bases (Mundo *mundo);

// Imprime para cada base do mundo: sua ID, lotação, o tamanho máximo que a fila atingiu e número de missões participadas.
void imprime_bases (Mundo *mundo);

// Imprime quantas missões foram cumpridas, quantas não foram, e calcula e imprime o percentual de conclusão.
void imprime_missoes (Mundo *mundo);

// Imprime a média de tentativas de todas as missões da simulação.
void imprime_tentativas(Mundo *mundo);

// Calcula e imprime a taxa de mortalidade dos heróis do mundo.
void imprime_mortalidade (Mundo *mundo);

#endif