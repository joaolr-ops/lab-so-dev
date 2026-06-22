#ifndef JOGADOR_H
#define JOGADOR_H

#include "tipos.h"
#include <string>

namespace jogador {

// Cria um jogador novo com nome dado.
Jogador criar(const std::string& nome);

// Adiciona um Pokemon ao time. Retorna false se o time estiver cheio (>=6).
bool adicionarAoTime(Jogador& j, const Pokemon& p);

// Retorna indice do primeiro Pokemon nao desmaiado, ou -1.
int primeiroVivo(const Jogador& j);

// True se todos os Pokemons do time estao desmaiados.
bool todoTimeDesmaiado(const Jogador& j);

// Adiciona ou aumenta quantidade de um item na mochila.
void adicionarItem(Jogador& j, const Item& item);

// Remove uma unidade de um item, retorna false se nao tinha.
bool consumirItem(Jogador& j, TipoItem tipo);

// Retorna quantidade de um item.
int quantidadeDoItem(const Jogador& j, TipoItem tipo);

// Mostra resumo do jogador: nome, dinheiro, insignias, time.
void mostrarStatus(const Jogador& j);

// Mostra time completo.
void mostrarTime(const Jogador& j);

// Mostra mochila.
void mostrarMochila(const Jogador& j);

// Cura todo o time no Centro Pokemon.
void curarTodoTime(Jogador& j);

}

#endif
