#include "jogador.h"
#include "pokemon_util.h"
#include "ui.h"

#include <iostream>

namespace jogador {

Jogador criar(const std::string& nome) {
    Jogador j;
    j.nome = nome;
    j.dinheiro = 1000;
    j.capituloAtual = 0;
    j.rivaisDerrotados = 0;
    j.pokemonsCapturados = 0;
    j.batalhasVencidas = 0;
    return j;
}

bool adicionarAoTime(Jogador& j, const Pokemon& p) {
    if (j.time.size() >= 6) return false;
    j.time.push_back(p);
    return true;
}

int primeiroVivo(const Jogador& j) {
    for (size_t i = 0; i < j.time.size(); i++) {
        if (!j.time[i].desmaiado()) return static_cast<int>(i);
    }
    return -1;
}

bool todoTimeDesmaiado(const Jogador& j) {
    return primeiroVivo(j) == -1;
}

void adicionarItem(Jogador& j, const Item& item) {
    for (auto& it : j.mochila) {
        if (it.tipo == item.tipo) {
            it.quantidade += item.quantidade;
            return;
        }
    }
    j.mochila.push_back(item);
}

bool consumirItem(Jogador& j, TipoItem tipo) {
    for (size_t i = 0; i < j.mochila.size(); i++) {
        if (j.mochila[i].tipo == tipo && j.mochila[i].quantidade > 0) {
            j.mochila[i].quantidade--;
            if (j.mochila[i].quantidade <= 0) {
                j.mochila.erase(j.mochila.begin() + i);
            }
            return true;
        }
    }
    return false;
}

int quantidadeDoItem(const Jogador& j, TipoItem tipo) {
    for (const auto& it : j.mochila) {
        if (it.tipo == tipo) return it.quantidade;
    }
    return 0;
}

void mostrarStatus(const Jogador& j) {
    ui::subtitulo("Treinador: " + j.nome);
    std::cout << "  Dinheiro: P$ " << j.dinheiro << "\n";
    std::cout << "  Insignias: " << j.insignias.size() << "/8\n";
    if (!j.insignias.empty()) {
        std::cout << "    ";
        for (size_t i = 0; i < j.insignias.size(); i++) {
            if (i > 0) std::cout << ", ";
            std::cout << j.insignias[i].nome;
        }
        std::cout << "\n";
    }
    std::cout << "  Pokemons capturados: " << j.pokemonsCapturados << "\n";
    std::cout << "  Batalhas vencidas: " << j.batalhasVencidas << "\n";
    std::cout << "  Time:\n";
    if (j.time.empty()) {
        std::cout << "    (vazio)\n";
    } else {
        for (size_t i = 0; i < j.time.size(); i++) {
            std::cout << "    " << (i + 1) << ") "
                      << pkmn::resumoCurto(j.time[i]);
            if (j.time[i].desmaiado()) std::cout << " [DESMAIADO]";
            std::cout << "\n";
        }
    }
}

void mostrarTime(const Jogador& j) {
    ui::subtitulo("Time de " + j.nome);
    if (j.time.empty()) {
        std::cout << "  (vazio)\n";
        return;
    }
    for (size_t i = 0; i < j.time.size(); i++) {
        std::cout << "  " << (i + 1) << ") "
                  << pkmn::resumoCurto(j.time[i]);
        if (j.time[i].desmaiado()) std::cout << " [DESMAIADO]";
        std::cout << "\n";
    }
}

void mostrarMochila(const Jogador& j) {
    ui::subtitulo("Mochila");
    if (j.mochila.empty()) {
        std::cout << "  (vazia)\n";
        return;
    }
    for (size_t i = 0; i < j.mochila.size(); i++) {
        const auto& it = j.mochila[i];
        std::cout << "  " << (i + 1) << ") " << it.nome
                  << " x" << it.quantidade
                  << " - " << it.descricao << "\n";
    }
}

void curarTodoTime(Jogador& j) {
    for (auto& p : j.time) pkmn::curaCompleta(p);
}

}
