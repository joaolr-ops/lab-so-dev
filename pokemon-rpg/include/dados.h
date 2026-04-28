#ifndef DADOS_H
#define DADOS_H

#include "tipos.h"
#include <string>
#include <vector>

// Fabrica de dados do jogo: Pokemons, ataques, itens, ginasios.
namespace dados {

// Cria um Pokemon a partir do nome e nivel inicial. Atributos sao calculados
// com base em uma "especie" interna.
Pokemon criarPokemon(const std::string& nome, int nivel);

// Lista de Pokemons selvagens disponiveis em uma rota (por nome).
std::vector<std::string> pokemonsDaRota(const std::string& rota);

// Fator de raridade de uma rota (faixa de niveis).
int nivelMinimoDaRota(const std::string& rota);
int nivelMaximoDaRota(const std::string& rota);

// Itens vendidos na loja.
std::vector<Item> catalogoLoja();

// Cria um item (com quantidade 1 por padrao).
Item criarItem(TipoItem tipo, int quantidade = 1);

}

#endif
