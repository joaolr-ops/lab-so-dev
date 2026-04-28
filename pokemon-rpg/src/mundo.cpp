#include "mundo.h"
#include "batalha.h"
#include "dados.h"
#include "jogador.h"
#include "pokemon_util.h"
#include "ui.h"

#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <vector>

namespace mundo {

static int rng(int minimo, int maximo) {
    if (minimo > maximo) std::swap(minimo, maximo);
    return minimo + std::rand() % (maximo - minimo + 1);
}

void centroPokemon(Jogador& j) {
    ui::titulo("Centro Pokemon");
    ui::falar("Enfermeira Joy",
              "Bem-vindo ao Centro Pokemon! Vou cuidar do seu time agora mesmo.");
    ui::pausa(300);
    jogador::curarTodoTime(j);
    ui::sucesso("Seu time foi totalmente recuperado!");
    ui::esperarEnter();
}

void loja(Jogador& j) {
    while (true) {
        ui::titulo("Loja Pokemon");
        std::cout << "  Saldo: P$ " << j.dinheiro << "\n";
        auto cat = dados::catalogoLoja();
        for (size_t i = 0; i < cat.size(); i++) {
            std::cout << "  " << (i + 1) << ") " << cat[i].nome
                      << " - P$ " << cat[i].preco
                      << " - " << cat[i].descricao << "\n";
        }
        std::cout << "  0) Sair\n";
        int op = ui::lerOpcao(0, static_cast<int>(cat.size()));
        if (op == 0) return;
        Item escolhido = cat[op - 1];
        std::cout << "Quantos comprar? (0 para cancelar): ";
        int q = ui::lerOpcao(0, 99);
        if (q <= 0) continue;
        int total = escolhido.preco * q;
        if (j.dinheiro < total) {
            ui::aviso("Voce nao tem dinheiro suficiente.");
            continue;
        }
        j.dinheiro -= total;
        Item it = escolhido;
        it.quantidade = q;
        jogador::adicionarItem(j, it);
        ui::sucesso("Comprou " + std::to_string(q) + "x " + it.nome
                    + " por P$ " + std::to_string(total) + ".");
    }
}

// Encontros aleatorios numa rota.
static Pokemon gerarSelvagem(const std::string& rota) {
    auto especies = dados::pokemonsDaRota(rota);
    std::string esc = especies[rng(0, static_cast<int>(especies.size()) - 1)];
    int nivel = rng(dados::nivelMinimoDaRota(rota),
                    dados::nivelMaximoDaRota(rota));
    return dados::criarPokemon(esc, nivel);
}

// Treinador generico baseado na rota.
static std::vector<Pokemon> timeTreinadorRota(const std::string& rota,
                                              const std::string& classe) {
    int min = dados::nivelMinimoDaRota(rota);
    int max = dados::nivelMaximoDaRota(rota);
    auto especies = dados::pokemonsDaRota(rota);
    int qtd = (rng(0, 1) == 0) ? 1 : 2;
    std::vector<Pokemon> v;
    for (int i = 0; i < qtd; i++) {
        std::string esc = especies[rng(0, static_cast<int>(especies.size()) - 1)];
        int nivel = rng(min, max + 1);
        v.push_back(dados::criarPokemon(esc, nivel));
    }
    (void)classe;
    return v;
}

void explorarRota(Jogador& j, const std::string& nomeRota) {
    ui::titulo("Voce entra na " + nomeRota);
    int passos = 0;
    while (true) {
        std::vector<std::string> opcoes = {
            "Andar mais um pouco",
            "Ver time",
            "Ver mochila",
            "Voltar para a cidade"
        };
        int op = ui::menu("O que fazer em " + nomeRota + "?", opcoes);

        if (op == 4) {
            ui::info("Voce decide voltar para a cidade.");
            return;
        }
        if (op == 2) { jogador::mostrarTime(j); ui::esperarEnter(); continue; }
        if (op == 3) { jogador::mostrarMochila(j); ui::esperarEnter(); continue; }

        passos++;
        // Eventos
        int evento = rng(1, 100);
        if (evento <= 50) {
            // Pokemon selvagem
            Pokemon selvagem = gerarSelvagem(nomeRota);
            ui::narrar("A grama alta se mexe...");
            ui::pausa(300);
            batalha::Resultado r = batalha::contraSelvagem(j, selvagem, nomeRota);
            if (r == batalha::Resultado::DerrotaJogador) {
                if (jogador::todoTimeDesmaiado(j)) return; // Sera tratado pela historia
            }
        } else if (evento <= 80) {
            // Treinador (a partir da Rota 2)
            if (nomeRota == "Rota 1") {
                ui::narrar("O caminho esta tranquilo... voce continua andando.");
            } else {
                std::vector<std::string> classes = {
                    "Jovem", "Pescador", "Exploradora", "Cientista",
                    "Andarilho", "Estudante"
                };
                std::string classe = classes[rng(0, static_cast<int>(classes.size()) - 1)];
                std::string nome = classe + " #" + std::to_string(rng(1, 99));
                std::string fala = "Vamos batalhar!";
                std::vector<Pokemon> time = timeTreinadorRota(nomeRota, classe);
                int recompensa = 80 + rng(0, 50);
                batalha::Resultado r =
                    batalha::contraTreinador(j, time, nome, fala, recompensa);
                if (r == batalha::Resultado::DerrotaJogador) return;
            }
        } else if (evento <= 92) {
            // Item achado
            std::vector<TipoItem> possiveis = {
                TipoItem::Pocao, TipoItem::Pokebola, TipoItem::SuperPocao,
                TipoItem::Antidoto, TipoItem::Pokebola
            };
            TipoItem tipo = possiveis[rng(0, static_cast<int>(possiveis.size()) - 1)];
            Item it = dados::criarItem(tipo, 1);
            jogador::adicionarItem(j, it);
            ui::sucesso("Voce encontrou 1x " + it.nome + " no chao!");
            ui::esperarEnter();
        } else {
            // Nada interessante
            ui::narrar("Tudo silencioso por aqui...");
            ui::esperarEnter();
        }

        // Limite de passos antes de voltar (evita rotas infinitas).
        if (passos >= 20) {
            ui::info("Voce explorou bastante a " + nomeRota + ". Vamos voltar.");
            return;
        }
    }
}

// ----- Sistema de ginasios -----

struct DadosGinasio {
    std::string cidade;
    std::string lider;
    std::string especialidade; // ex: "tipo Pedra"
    Tipo tipo;
    std::string insignia;
    std::vector<std::pair<std::string,int>> time; // nome, nivel
    int recompensa;
};

static std::vector<DadosGinasio> listaGinasios() {
    return {
        {
            "Cidade Pedregal", "Brock", "Pedra", Tipo::Pedra, "Insignia da Rocha",
            {{"Geodude", 12}, {"Geodude", 14}}, 200
        },
        {
            "Cidade Cascata", "Misty", "Agua", Tipo::Agua, "Insignia da Cascata",
            {{"Squirtle", 18}, {"Wartortle", 21}}, 350
        },
        {
            "Cidade Eletra", "Surge", "Eletrico", Tipo::Eletrico, "Insignia do Trovao",
            {{"Pikachu", 24}, {"Raichu", 26}}, 500
        },
        {
            "Cidade Erva", "Erika", "Planta", Tipo::Planta, "Insignia do Arco-Iris",
            {{"Bulbassauro", 28}, {"Ivyssauro", 30}}, 700
        },
        {
            "Cidade Sombria", "Koga", "Veneno", Tipo::Veneno, "Insignia da Alma",
            {{"Gastly", 30}, {"Haunter", 33}}, 900
        },
        {
            "Cidade Sabia", "Sabrina", "Psiquico", Tipo::Psiquico, "Insignia do Pantano",
            {{"Abra", 35}, {"Kadabra", 38}}, 1100
        },
        {
            "Cidade Brasa", "Blaine", "Fogo", Tipo::Fogo, "Insignia do Vulcao",
            {{"Charmander", 38}, {"Charmeleon", 40}, {"Charizard", 42}}, 1500
        },
        {
            "Cidade Final", "Giovanni", "Variado", Tipo::Pedra, "Insignia da Terra",
            {{"Geodude", 40}, {"Graveler", 42}, {"Machoke", 44}, {"Dragonair", 45}}, 2000
        }
    };
}

// Determina o ginasio "atual" pela quantidade de insignias do jogador.
static int idxGinasioAtual(const Jogador& j) {
    return static_cast<int>(j.insignias.size());
}

static bool desafiarGinasio(Jogador& j, const DadosGinasio& g) {
    ui::titulo("Ginasio: " + g.cidade);
    ui::falar(g.lider, "Eu sou " + g.lider + ", lider deste ginasio!");
    ui::falar(g.lider, "Minha especialidade e o tipo " + g.especialidade + ". Mostre-me sua forca!");
    std::vector<Pokemon> time;
    for (auto& par : g.time) {
        time.push_back(dados::criarPokemon(par.first, par.second));
    }
    auto r = batalha::contraTreinador(j, time, g.lider,
                                      "Vou te dar uma licao!", g.recompensa);
    if (r == batalha::Resultado::VitoriaJogador) {
        Insignia ins{g.insignia, g.cidade, g.lider, g.tipo};
        j.insignias.push_back(ins);
        ui::falar(g.lider, "Voce me venceu! Aqui esta sua " + g.insignia + "!");
        ui::sucesso("Voce ganhou a " + g.insignia + "!");
        return true;
    } else {
        ui::falar(g.lider, "Voce ainda nao esta pronto. Treine mais!");
        return false;
    }
}

bool visitarCidade(Jogador& j, const std::string& nomeCidade) {
    auto ginasios = listaGinasios();
    // Encontrar dados do ginasio dessa cidade (pode nao existir).
    int idxG = -1;
    for (size_t i = 0; i < ginasios.size(); i++) {
        if (ginasios[i].cidade == nomeCidade) {
            idxG = static_cast<int>(i);
            break;
        }
    }

    int ginasioPermitido = idxGinasioAtual(j);

    while (true) {
        ui::titulo(nomeCidade);
        std::vector<std::string> opcoes;
        opcoes.push_back("Centro Pokemon");
        opcoes.push_back("Loja");
        opcoes.push_back("Ver status");
        opcoes.push_back("Ver time");
        opcoes.push_back("Ver mochila");
        if (idxG >= 0) {
            std::string desc = "Ginasio (" + ginasios[idxG].lider + " - "
                + ginasios[idxG].especialidade + ")";
            if (idxG != ginasioPermitido) desc += " [bloqueado]";
            opcoes.push_back(desc);
        }
        opcoes.push_back("Sair da cidade");

        int op = ui::menu("O que fazer em " + nomeCidade + "?", opcoes);
        if (op == 1) { centroPokemon(j); }
        else if (op == 2) { loja(j); }
        else if (op == 3) { jogador::mostrarStatus(j); ui::esperarEnter(); }
        else if (op == 4) { jogador::mostrarTime(j); ui::esperarEnter(); }
        else if (op == 5) { jogador::mostrarMochila(j); ui::esperarEnter(); }
        else {
            // Pode ser ginasio ou sair, dependendo se idxG >= 0
            int opcaoSair = (idxG >= 0) ? 7 : 6;
            int opcaoGinasio = 6;
            if (idxG >= 0 && op == opcaoGinasio) {
                if (idxG != ginasioPermitido) {
                    ui::aviso("Voce ainda nao tem requisitos para desafiar este ginasio.");
                    ui::info("Conquiste primeiro a " + ginasios[ginasioPermitido].insignia + ".");
                    ui::esperarEnter();
                    continue;
                }
                bool venceu = desafiarGinasio(j, ginasios[idxG]);
                ui::esperarEnter();
                if (venceu) return true;
            } else if (op == opcaoSair) {
                return false;
            }
        }
    }
}

}
