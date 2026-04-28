// Pokemon Console RPG
// Ponto de entrada do jogo. Inicializa RNG, mostra menu inicial e
// delega para o modulo de historia.
//
// Compile com:
//   make
// e execute com:
//   ./pokemon

#include "historia.h"
#include "jogador.h"
#include "tipos.h"
#include "ui.h"

#include <cstdlib>
#include <ctime>
#include <iostream>
#include <string>

static void menuPrincipal(Jogador& j) {
    while (true) {
        ui::limpar();
        ui::titulo("POKEMON CONSOLE RPG");
        std::cout << "\n";
        std::cout << "  Bem-vindo ao mundo dos Pokemon!\n";
        std::cout << "  Inspirado nos jogos classicos Fire Red / Leaf Green.\n";
        std::cout << "\n";

        std::vector<std::string> opcoes = {
            "Novo jogo",
            "Como jogar",
            "Creditos",
            "Sair"
        };
        int op = ui::menu("Menu Principal", opcoes);

        if (op == 1) {
            j = jogador::criar("");
            historia::introducao(j);
            historia::loopPrincipal(j);
            return;
        } else if (op == 2) {
            ui::titulo("Como jogar");
            std::cout << "\n";
            std::cout
                << "  - Voce e um treinador iniciante. Escolha um Pokemon\n"
                << "    inicial e parta para conquistar as 8 insignias.\n"
                << "  - Em rotas, eventos sao gerados aleatoriamente: encontros\n"
                << "    com Pokemon selvagens, treinadores e itens.\n"
                << "  - Em batalha, voce pode atacar, trocar, usar item, fugir\n"
                << "    (so contra selvagens) ou capturar (com Pokebolas).\n"
                << "  - Use o Centro Pokemon para se curar e a Loja para itens.\n"
                << "  - Ginasios sao desbloqueados conforme voce ganha insignias.\n"
                << "  - Vencendo todos, voce desafia a Liga Pokemon e o Campeao.\n"
                << "  - Controles: digite o numero da opcao desejada e ENTER.\n";
            std::cout << "\n";
            ui::esperarEnter();
        } else if (op == 3) {
            historia::creditos();
        } else {
            ui::info("Ate a proxima, treinador!");
            std::exit(0);
        }
    }
}

int main() {
    std::srand(static_cast<unsigned>(std::time(nullptr)));
    Jogador j = jogador::criar("");
    menuPrincipal(j);
    return 0;
}
