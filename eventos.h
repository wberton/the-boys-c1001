// WILSON BERTONCELLO JUNIOR
// GRR 20240430

#ifndef EVENTOS
#define EVENTOS

#include "entidades.h"
#include "fprio.h"

/* Eventos que acontecem durante a simulção. */

// Agenda os primeiros eventos para iniciar a simulação.
void ev_iniciais (Mundo *mundo, struct fprio_t *LEF);

/* Evento CHEGA */
// Representa um herói chegando em uma base no instante tempo. Ao chegar,
// o herói analisa o tamanho da fila e decide se espera para entrar ou desiste.
void ev_chega (int tempo, Heroi *heroi, Base *base, struct fprio_t *LEF);

/* Evento ESPERA */
// O herói entra na fila de espera da base. Assim que heroi entrar na fila, o
// porteiro da base deve ser avisado para verificar a fila.
void ev_espera (int tempo, Heroi *heroi, Base *base, struct fprio_t *LEF);

/* Evento DESISTE */
// O herói desiste de entrar na base, escolhe uma base aleatória e viaja para lá.
void ev_desiste (int tempo, Heroi *heroi, Base *base, Mundo *mundo, struct fprio_t *LEF);

/* Evento AVISA */
// O porteiro da base trata a fila de espera.
void ev_avisa (int tempo, Base *base, struct fprio_t *LEF);

/* Evento ENTRA */
// O herói entra na base. Ao entrar, o herói decide quanto tempo vai ficar e
// agenda sua saída.
void ev_entra (int tempo, Heroi *heroi, Base *base, struct fprio_t *LEF);

/* Evento SAI */
// O herói sai da base. Ao sair, escolhe uma base de destino para viajar;
// o porteiro de base é avisado, pois uma vaga foi liberada.
void ev_sai (int tempo, Heroi *heroi, Base *base, Mundo *mundo, struct fprio_t *LEF);

/* Evento VIAJA */
// O herói se desloca para uma base aleatória (que pode ser a mesma onde já está). 
void ev_viaja (int tempo, Heroi *heroi, Base *base_destino, Mundo *mundo, struct fprio_t *LEF);

/* Evento MORRE */
// O herói morre no instante tempo.
void ev_morre (int tempo, Heroi *heroi, Base *base, Missao *missao, struct fprio_t *LEF);

/* Evento MISSÃO */
// Uma missão é disparada no instante tempo:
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
void ev_missao (int tempo, Missao *missao, Mundo *mundo, struct fprio_t *LEF);

/* Evento FIM */
// Encerra a simulação no instante tempo.
void ev_fim (int tempo, int total_eventos, Mundo *mundo);

#endif