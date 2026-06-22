#ifndef BATALHA_H
#define BATALHA_H

#include "tipos.h"
#include <string>
#include <vector>

namespace batalha {

enum class Resultado {
    VitoriaJogador,
    DerrotaJogador,
    Capturado,
    Fugiu
};

// Batalha contra Pokemon selvagem. permitirCaptura/permitirFuga controlam acoes.
Resultado contraSelvagem(Jogador& jogador, Pokemon selvagem,
                         const std::string& localDescricao);

// Batalha contra um treinador (com seu time e nome).
Resultado contraTreinador(Jogador& jogador, std::vector<Pokemon> timeInimigo,
                          const std::string& nomeInimigo,
                          const std::string& fala,
                          int recompensa);

}

#endif
