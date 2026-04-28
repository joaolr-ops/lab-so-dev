#ifndef HISTORIA_H
#define HISTORIA_H

#include "tipos.h"

namespace historia {

// Introducao com o professor e escolha de Pokemon inicial.
void introducao(Jogador& j);

// Loop principal por capitulo. Cada capitulo libera nova cidade/ginasio.
void loopPrincipal(Jogador& j);

// Tela de creditos finais.
void creditos();

// Mostra tela de game over (todo time desmaiado fora de batalha de historia).
void gameOver(Jogador& j);

}

#endif
