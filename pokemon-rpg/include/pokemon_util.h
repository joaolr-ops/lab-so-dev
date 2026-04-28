#ifndef POKEMON_UTIL_H
#define POKEMON_UTIL_H

#include "tipos.h"
#include <string>

namespace pkmn {

// Recalcula atributos com base no nivel (formula simplificada).
void recalcularAtributos(Pokemon& p);

// Aplica ganho de XP, sobe niveis e evolui se possivel. Imprime mensagens.
void ganharXP(Pokemon& p, int xp);

// Restaura totalmente um Pokemon (HP + PP).
void curaCompleta(Pokemon& p);

// Restaura HP (limitado ao maximo).
void curarHP(Pokemon& p, int valor);

// Tenta evoluir caso atinja o nivel. Retorna true se evoluiu.
bool tentarEvoluir(Pokemon& p);

// Imprime um resumo curto do Pokemon (uma linha).
std::string resumoCurto(const Pokemon& p);

// Imprime uma ficha detalhada do Pokemon.
void mostrarFicha(const Pokemon& p);

}

#endif
