#ifndef MUNDO_H
#define MUNDO_H

#include "tipos.h"
#include <string>

namespace mundo {

// Centro Pokemon: cura time e oferece dialogo. Sempre disponivel.
void centroPokemon(Jogador& j);

// Loja: vende itens e permite comprar com dinheiro do jogador.
void loja(Jogador& j);

// Explora uma rota. Pode ter encontros selvagens, treinadores, itens.
void explorarRota(Jogador& j, const std::string& nomeRota);

// Cidade: hub com opcoes (centro, loja, sair, ginasio se houver).
// Retorna true se o jogador derrotou o lider deste capitulo (avanca historia).
bool visitarCidade(Jogador& j, const std::string& nomeCidade);

}

#endif
