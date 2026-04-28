#include "historia.h"
#include "batalha.h"
#include "dados.h"
#include "jogador.h"
#include "mundo.h"
#include "pokemon_util.h"
#include "ui.h"

#include <cstdlib>
#include <iostream>
#include <vector>

namespace historia {

// ----- Capitulos -----
struct Capitulo {
    std::string nomeCidade;
    std::string nomeRota;
    std::string textoIntro;
    bool temRival;
    std::vector<std::pair<std::string,int>> timeRival; // nome, nivel
};

static std::vector<Capitulo> listaCapitulos() {
    return {
        {
            "Cidade Pedregal", "Rota 1",
            "Voce parte da Cidade Inicial rumo a Cidade Pedregal, onde fica o "
            "primeiro ginasio. Os caminhos da Rota 1 estao cheios de Pokemons fracos, "
            "ideais para comecar a treinar.",
            true,
            {{"Rattata", 5}, {"Pidgey", 6}}
        },
        {
            "Cidade Cascata", "Rota 2",
            "Apos vencer Brock, voce segue para a Cidade Cascata, onde Misty domina "
            "o ginasio de tipo Agua.",
            false, {}
        },
        {
            "Cidade Eletra", "Rota 3",
            "A Cidade Eletra e famosa por seus fios eletricos zumbindo. Surge, "
            "tenente do exercito, espera por desafiantes.",
            true,
            {{"Pikachu", 16}, {"Pidgeotto", 18}}
        },
        {
            "Cidade Erva", "Rota 4",
            "Os jardins floridos da Cidade Erva escondem o ginasio de Erika.",
            false, {}
        },
        {
            "Cidade Sombria", "Rota 5",
            "Sombras se movem nos becos da Cidade Sombria. O ninja Koga aguarda...",
            true,
            {{"Pidgeotto", 22}, {"Wartortle", 24}, {"Charmeleon", 25}}
        },
        {
            "Cidade Sabia", "Rota 6",
            "Os arranha-ceus da Cidade Sabia abrigam Sabrina, mestra do tipo Psiquico.",
            false, {}
        },
        {
            "Cidade Brasa", "Rota 6",
            "O calor da Cidade Brasa anuncia Blaine, lider do tipo Fogo.",
            true,
            {{"Pidgeotto", 32}, {"Wartortle", 34}, {"Charmeleon", 36}}
        },
        {
            "Cidade Final", "Rota 6",
            "Apenas treinadores de elite chegam ate a Cidade Final, onde Giovanni "
            "espera com seu time devastador.",
            false, {}
        }
    };
}

// ----- Introducao -----
void introducao(Jogador& j) {
    ui::limpar();
    ui::titulo("POKEMON CONSOLE RPG");
    ui::narrar("Bem-vindo ao mundo dos Pokemon!");
    ui::pausa(300);
    ui::falar("Professor Carvalho",
              "Ola! Eu sou o Professor Carvalho. Sou estudioso de Pokemons.");
    ui::falar("Professor Carvalho",
              "Voce esta prestes a comecar sua jornada como treinador!");
    ui::esperarEnter();

    if (j.nome.empty()) {
        j.nome = ui::lerTexto("Como devemos chamar voce, treinador? ");
    }
    ui::falar("Professor Carvalho",
              "Otimo! Bem-vindo, " + j.nome + "!");
    ui::falar("Professor Carvalho",
              "Aqui temos tres Pokebolas. Cada uma contem um Pokemon especial. Escolha um:");

    std::vector<std::string> opcoes = {
        "Bulbassauro (Planta/Veneno) - Equilibrado",
        "Charmander  (Fogo)          - Ataque alto",
        "Squirtle    (Agua)          - Defesa alta"
    };
    int op = ui::menu("Pokemon inicial", opcoes);

    std::string escolha = "Bulbassauro";
    if (op == 1) escolha = "Bulbassauro";
    else if (op == 2) escolha = "Charmander";
    else if (op == 3) escolha = "Squirtle";

    Pokemon inicial = dados::criarPokemon(escolha, 5);
    jogador::adicionarAoTime(j, inicial);
    ui::sucesso("Voce escolheu " + escolha + "!");
    ui::falar("Professor Carvalho",
              "Excelente escolha! Cuide bem dele.");

    // Itens iniciais
    jogador::adicionarItem(j, dados::criarItem(TipoItem::Pokebola, 5));
    jogador::adicionarItem(j, dados::criarItem(TipoItem::Pocao, 3));
    ui::info("Voce recebeu 5 Pokebolas e 3 Pocoes para a viagem.");
    ui::esperarEnter();

    // Encontro do rival
    ui::falar("???",
              "Ah, voce ai!");
    ui::falar("Rival",
              "Eu sou Gary, neto do professor. Tambem vou comecar minha jornada!");
    ui::falar("Rival",
              "Que tal uma batalha rapida pra eu ver do que voce e capaz?");

    // Rival escolhe Pokemon que tem vantagem
    std::string pokeRival = "Charmander";
    if (escolha == "Charmander") pokeRival = "Squirtle";
    else if (escolha == "Squirtle") pokeRival = "Bulbassauro";
    else if (escolha == "Bulbassauro") pokeRival = "Charmander";

    std::vector<Pokemon> timeRival = {
        dados::criarPokemon(pokeRival, 5)
    };
    batalha::Resultado r =
        batalha::contraTreinador(j, timeRival, "Gary",
                                 "Voce nao tem chance, novato!", 100);
    if (r == batalha::Resultado::VitoriaJogador) {
        ui::falar("Rival",
                  "Que sorte de iniciante! Vamos nos encontrar de novo, " + j.nome + "!");
        j.rivaisDerrotados++;
    } else {
        ui::falar("Rival",
                  "Era de se esperar! Mas o Professor te deu pocoes, entao vou facilitar e te deixar continuar.");
        // Empata o jogo: garante pelo menos 1 Pokemon vivo para a aventura
        for (auto& p : j.time) {
            if (p.desmaiado()) p.hp = std::max(1, p.hpMax / 2);
        }
    }
    ui::esperarEnter();
    ui::limpar();
}

// ----- Encontro com rival recorrente -----
static void batalhaRival(Jogador& j, std::vector<std::pair<std::string,int>> time) {
    ui::falar("Rival Gary",
              "Encontrei voce de novo, " + j.nome + "! Hora da revanche!");
    std::vector<Pokemon> tr;
    for (auto& par : time) tr.push_back(dados::criarPokemon(par.first, par.second));
    auto r = batalha::contraTreinador(j, tr, "Gary",
                                      "Eu vou ser o melhor!", 200);
    if (r == batalha::Resultado::VitoriaJogador) {
        ui::falar("Rival Gary",
                  "Outra vez?! Da proxima vez voce nao vai ter tanta sorte!");
        j.rivaisDerrotados++;
    } else {
        ui::falar("Rival Gary", "Hahaha! Voce ainda tem muito que aprender.");
    }
    ui::esperarEnter();
}

// ----- Loop principal -----
void loopPrincipal(Jogador& j) {
    auto capitulos = listaCapitulos();
    int& cap = j.capituloAtual;
    while (cap < static_cast<int>(capitulos.size())) {
        const Capitulo& c = capitulos[cap];

        ui::limpar();
        ui::titulo("Capitulo " + std::to_string(cap + 1) + ": " + c.nomeCidade);
        ui::narrar(c.textoIntro);
        ui::esperarEnter();

        // Rival no inicio do capitulo
        if (c.temRival) {
            batalhaRival(j, c.timeRival);
            if (jogador::todoTimeDesmaiado(j)) {
                gameOver(j);
                continue;
            }
        }

        // Loop de exploracao + cidade ate vencer o ginasio
        bool capituloConcluido = false;
        while (!capituloConcluido) {
            std::vector<std::string> opcoes = {
                "Explorar " + c.nomeRota,
                "Visitar " + c.nomeCidade,
                "Ver status",
                "Salvar progresso (autosave - apenas mostra)",
                "Sair do jogo"
            };
            int op = ui::menu("Capitulo " + std::to_string(cap + 1), opcoes);

            if (op == 1) {
                mundo::explorarRota(j, c.nomeRota);
                if (jogador::todoTimeDesmaiado(j)) {
                    gameOver(j);
                    if (jogador::todoTimeDesmaiado(j)) {
                        // Ainda assim caso, sai do jogo (de seguranca)
                        return;
                    }
                }
            } else if (op == 2) {
                bool venceuGinasio = mundo::visitarCidade(j, c.nomeCidade);
                if (venceuGinasio) capituloConcluido = true;
                if (jogador::todoTimeDesmaiado(j)) gameOver(j);
            } else if (op == 3) {
                jogador::mostrarStatus(j);
                ui::esperarEnter();
            } else if (op == 4) {
                ui::info("Progresso registrado em memoria. (Salvar em arquivo: expansao futura)");
                ui::esperarEnter();
            } else if (op == 5) {
                ui::aviso("Tem certeza que deseja sair? (1) Sim  (2) Nao");
                int s = ui::lerOpcao(1, 2);
                if (s == 1) {
                    ui::info("Ate a proxima, " + j.nome + "!");
                    std::exit(0);
                }
            }
        }

        cap++;
    }

    // Apos vencer todos os ginasios -> campeao final
    ui::limpar();
    ui::titulo("Liga Pokemon - Final");
    ui::narrar("Com 8 insignias, voce e desafiado a enfrentar o Campeao da Liga!");
    ui::esperarEnter();

    ui::falar("Campea Lance",
              "Voce chegou longe, " + j.nome + ". Mas sou eu quem rege o ceu!");
    std::vector<Pokemon> timeCampeao = {
        dados::criarPokemon("Pidgeotto", 48),
        dados::criarPokemon("Charizard", 50),
        dados::criarPokemon("Dragonair", 52),
        dados::criarPokemon("Dragonair", 54),
    };
    auto r = batalha::contraTreinador(j, timeCampeao, "Lance",
                                      "Sou a Campea! Mostre seu valor!", 5000);
    if (r == batalha::Resultado::VitoriaJogador) {
        ui::falar("Campea Lance",
                  "Eu... fui derrotada! Voce e o(a) novo(a) Campeao(a)!");
        ui::titulo("FIM - VOCE E CAMPEAO!");
        ui::narrar("Sua jornada como mestre Pokemon comeca aqui...");
        creditos();
    } else {
        ui::falar("Campea Lance",
                  "Treine mais, jovem treinador. A Liga estara sempre aqui.");
        // Volta ao centro Pokemon e permite tentar de novo no proximo ciclo
        jogador::curarTodoTime(j);
        ui::info("Voce volta ao Centro Pokemon e pode tentar a Liga novamente.");
        ui::esperarEnter();
        // Permite re-tentar
        loopPrincipal(j);
    }
}

void creditos() {
    ui::limpar();
    ui::titulo("CREDITOS");
    ui::narrar("Pokemon Console RPG");
    ui::narrar("Inspirado em Pokemon Fire Red.");
    std::cout << "\n";
    std::cout << "  Disciplina: Programacao\n";
    std::cout << "  Equipe:     (preencher nomes dos alunos)\n";
    std::cout << "  Professor:  (preencher nome do professor)\n";
    std::cout << "  Engine:     C++ puro (console)\n";
    std::cout << "\n";
    ui::narrar("Obrigado por jogar!");
    ui::esperarEnter();
    std::exit(0);
}

void gameOver(Jogador& j) {
    ui::limpar();
    ui::titulo("Voce desmaiou!");
    ui::narrar("Sua visao escurece... voce acorda no Centro Pokemon mais proximo.");
    int perda = j.dinheiro / 4;
    j.dinheiro -= perda;
    if (j.dinheiro < 0) j.dinheiro = 0;
    if (perda > 0) ui::aviso("Perdeu P$ " + std::to_string(perda) + " na confusao.");
    jogador::curarTodoTime(j);
    ui::sucesso("Seu time foi recuperado pela Enfermeira Joy.");
    ui::esperarEnter();
}

}
