#include "batalha.h"
#include "dados.h"
#include "jogador.h"
#include "pokemon_util.h"
#include "ui.h"

#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <sstream>

namespace batalha {

// ----- Helpers internos -----

static int rng(int minimo, int maximo) {
    if (minimo > maximo) std::swap(minimo, maximo);
    int faixa = maximo - minimo + 1;
    return minimo + std::rand() % faixa;
}

static double aleatorio(double a, double b) {
    int r = std::rand() % 1000;
    return a + (b - a) * (r / 999.0);
}

// Calcula dano com base em ataque/defesa, poder, vantagem de tipo e variacao.
static int calcularDano(const Pokemon& atacante, const Pokemon& defensor, const Ataque& a) {
    if (a.poder <= 0) return 0;

    double mult = multiplicadorTipo(a.tipo, defensor.tipo);
    if (defensor.temDoisTipos && defensor.tipoSecundario != defensor.tipo) {
        mult *= multiplicadorTipo(a.tipo, defensor.tipoSecundario);
    }

    // STAB (mesmo tipo do atacante)
    double stab = 1.0;
    if (a.tipo == atacante.tipo ||
        (atacante.temDoisTipos && a.tipo == atacante.tipoSecundario)) {
        stab = 1.5;
    }

    double base =
        ((2.0 * atacante.nivel / 5.0 + 2.0) * a.poder *
         (static_cast<double>(atacante.ataque) / std::max(1, defensor.defesa))) / 50.0 + 2.0;
    double rand = aleatorio(0.85, 1.0);
    double critico = (rng(1, 16) == 1) ? 1.5 : 1.0;
    double dano = base * stab * mult * rand * critico;

    if (critico > 1.0) ui::info("Acerto critico!");
    if (mult > 1.0) ui::info("E muito eficaz!");
    else if (mult > 0.0 && mult < 1.0) ui::info("Nao foi muito eficaz...");
    else if (mult <= 0.0) {
        ui::info("Nao teve efeito!");
        return 0;
    }

    int d = static_cast<int>(dano);
    if (d < 1) d = 1;
    return d;
}

static int xpPorVitoria(const Pokemon& derrotado, bool selvagem) {
    int base = derrotado.nivel * (selvagem ? 5 : 8);
    return base + rng(0, derrotado.nivel);
}

static int dinheiroPorVitoria(const std::vector<Pokemon>& timeInimigo, int recompensaTreinador) {
    if (recompensaTreinador > 0) return recompensaTreinador;
    int total = 0;
    for (const auto& p : timeInimigo) total += p.nivel * 10;
    return total;
}

// Calcula chance de captura (0..1).
static double chanceCaptura(const Pokemon& alvo, TipoItem bola) {
    double bonusBola = 1.0;
    if (bola == TipoItem::SuperBola) bonusBola = 1.5;
    if (bola == TipoItem::UltraBola) bonusBola = 2.0;
    double razaoHP = static_cast<double>(alvo.hp) / std::max(1, alvo.hpMax);
    // Quanto menor o HP, maior a chance.
    double base = (alvo.taxaCaptura / 255.0);
    double chance = base * bonusBola * (1.0 - 0.6 * razaoHP);
    if (chance < 0.05) chance = 0.05;
    if (chance > 0.95) chance = 0.95;
    return chance;
}

// Mostra status compacto da batalha.
static void mostrarBarras(const Pokemon& meu, const Pokemon& inimigo,
                          const std::string& descInimigo) {
    ui::linha('-', 60);
    std::cout << "  Inimigo: " << inimigo.nome
              << " Lv." << inimigo.nivel
              << " HP " << std::max(0, inimigo.hp) << "/" << inimigo.hpMax;
    if (!descInimigo.empty()) std::cout << " (" << descInimigo << ")";
    std::cout << "\n";
    std::cout << "  Voce:    " << meu.nome
              << " Lv." << meu.nivel
              << " HP " << std::max(0, meu.hp) << "/" << meu.hpMax << "\n";
    ui::linha('-', 60);
}

// Acao do inimigo: escolhe o ataque com maior dano esperado (bem simples).
static int acaoInimigo(const Pokemon& inimigo, const Pokemon& meu) {
    int melhor = 0;
    int melhorDano = -1;
    for (size_t i = 0; i < inimigo.ataques.size(); i++) {
        if (inimigo.ataques[i].pp <= 0) continue;
        // Estimativa rapida (sem variacao aleatoria).
        const Ataque& a = inimigo.ataques[i];
        if (a.poder <= 0) continue;
        double mult = multiplicadorTipo(a.tipo, meu.tipo);
        if (meu.temDoisTipos)
            mult *= multiplicadorTipo(a.tipo, meu.tipoSecundario);
        double estim = a.poder * mult;
        if (estim > melhorDano) {
            melhorDano = static_cast<int>(estim);
            melhor = static_cast<int>(i);
        }
    }
    return melhor;
}

// Menu para escolher Pokemon do time. Retorna -1 se cancelar.
static int escolherPokemonTime(Jogador& j, int indiceAtivo, bool obrigatorio) {
    while (true) {
        jogador::mostrarTime(j);
        if (!obrigatorio) std::cout << "  0) Voltar\n";
        std::cout << "Escolha um Pokemon: ";
        int max = static_cast<int>(j.time.size());
        int min = obrigatorio ? 1 : 0;
        int op = ui::lerOpcao(min, max);
        if (op == 0) return -1;
        int idx = op - 1;
        if (idx == indiceAtivo) {
            ui::aviso("Esse Pokemon ja esta em campo.");
            continue;
        }
        if (j.time[idx].desmaiado()) {
            ui::aviso("Esse Pokemon esta desmaiado.");
            continue;
        }
        return idx;
    }
}

// Tenta usar item dentro da batalha. Retorna true se gastou turno.
static bool usarItem(Jogador& j, Pokemon& meu, Pokemon& inimigo,
                     bool selvagem, bool& capturado) {
    if (j.mochila.empty()) {
        ui::aviso("Sua mochila esta vazia.");
        return false;
    }
    jogador::mostrarMochila(j);
    std::cout << "  0) Voltar\n";
    int op = ui::lerOpcao(0, static_cast<int>(j.mochila.size()));
    if (op == 0) return false;
    Item& it = j.mochila[op - 1];

    switch (it.tipo) {
        case TipoItem::Pocao:
        case TipoItem::SuperPocao: {
            int cura = (it.tipo == TipoItem::Pocao) ? 30 : 80;
            if (meu.hp == meu.hpMax) {
                ui::aviso(meu.nome + " ja esta com HP cheio.");
                return false;
            }
            pkmn::curarHP(meu, cura);
            ui::sucesso(meu.nome + " recuperou HP. (" +
                        std::to_string(meu.hp) + "/" +
                        std::to_string(meu.hpMax) + ")");
            jogador::consumirItem(j, it.tipo);
            return true;
        }
        case TipoItem::Reviver: {
            int alvo = -1;
            for (size_t i = 0; i < j.time.size(); i++) {
                if (j.time[i].desmaiado()) {
                    std::cout << "  " << (i + 1) << ") " << pkmn::resumoCurto(j.time[i]) << "\n";
                    if (alvo == -1) alvo = static_cast<int>(i);
                }
            }
            if (alvo == -1) {
                ui::aviso("Ninguem esta desmaiado.");
                return false;
            }
            std::cout << "Escolha quem reanimar: ";
            int op2 = ui::lerOpcao(1, static_cast<int>(j.time.size()));
            if (!j.time[op2 - 1].desmaiado()) {
                ui::aviso("Esse Pokemon nao esta desmaiado.");
                return false;
            }
            j.time[op2 - 1].hp = j.time[op2 - 1].hpMax / 2;
            ui::sucesso(j.time[op2 - 1].nome + " foi reanimado!");
            jogador::consumirItem(j, it.tipo);
            return true;
        }
        case TipoItem::Pokebola:
        case TipoItem::SuperBola:
        case TipoItem::UltraBola: {
            if (!selvagem) {
                ui::aviso("Nao se pode capturar Pokemon de treinador!");
                return false;
            }
            double chance = chanceCaptura(inimigo, it.tipo);
            ui::info("Voce arremessa " + it.nome + "...");
            ui::pausa(300);
            // 3 chacoalhadas
            bool sucesso = true;
            for (int s = 1; s <= 3; s++) {
                ui::info("  ...chacoalhada " + std::to_string(s));
                ui::pausa(250);
                if (aleatorio(0, 1) > chance) {
                    sucesso = false;
                    break;
                }
            }
            jogador::consumirItem(j, it.tipo);
            if (sucesso) {
                ui::sucesso("Voce capturou " + inimigo.nome + "!");
                capturado = true;
            } else {
                ui::aviso(inimigo.nome + " escapou da Pokebola!");
            }
            return true;
        }
        case TipoItem::Antidoto: {
            ui::info("Antidoto nao tem efeito mecanico aqui (narrativo).");
            return false;
        }
    }
    return false;
}

// Aplica um ataque. Retorna o dano causado.
static int aplicarAtaque(Pokemon& atacante, Pokemon& defensor, Ataque& a, bool ehJogador) {
    if (a.pp <= 0) {
        ui::aviso(atacante.nome + " nao tem PP em " + a.nome + "!");
        return 0;
    }
    a.pp--;
    std::string quem = ehJogador ? atacante.nome : ("Inimigo " + atacante.nome);
    ui::info(quem + " usou " + a.nome + "!");

    // Acerto?
    if (rng(1, 100) > a.precisao) {
        ui::info("...mas errou!");
        return 0;
    }
    int d = calcularDano(atacante, defensor, a);
    if (d > 0) {
        defensor.hp -= d;
        if (defensor.hp < 0) defensor.hp = 0;
        ui::info("Causou " + std::to_string(d) + " de dano.");
    } else {
        // ataque de poder 0 (status). Para simplicidade, da pequeno boost.
        ui::info("(efeito narrativo)");
    }
    return d;
}

// ----- Loop principal de batalha -----

static Resultado loopBatalha(Jogador& jogador, std::vector<Pokemon>& timeInimigo,
                             const std::string& nomeInimigo,
                             bool selvagem, bool permitirFuga,
                             const std::string& descInimigo,
                             int& xpAcumulado, int& dinheiroGanho,
                             int recompensaTreinador) {
    int idxJogador = jogador::primeiroVivo(jogador);
    int idxInimigo = 0;
    bool capturado = false;
    xpAcumulado = 0;

    if (idxJogador == -1) return Resultado::DerrotaJogador;

    while (true) {
        Pokemon& meu = jogador.time[idxJogador];
        Pokemon& inimigo = timeInimigo[idxInimigo];

        if (meu.desmaiado()) {
            ui::aviso(meu.nome + " desmaiou!");
            int novo = jogador::primeiroVivo(jogador);
            if (novo == -1) return Resultado::DerrotaJogador;
            ui::info("Escolha o proximo Pokemon.");
            int e = escolherPokemonTime(jogador, -1, true);
            if (e < 0) e = novo;
            idxJogador = e;
            continue;
        }
        if (inimigo.desmaiado()) {
            ui::sucesso("Inimigo " + inimigo.nome + " desmaiou!");
            int xp = xpPorVitoria(inimigo, selvagem);
            pkmn::ganharXP(meu, xp);
            xpAcumulado += xp;
            // Proximo inimigo (treinador)
            bool achou = false;
            for (size_t i = 0; i < timeInimigo.size(); i++) {
                if (!timeInimigo[i].desmaiado()) {
                    idxInimigo = static_cast<int>(i);
                    achou = true;
                    if (!selvagem) {
                        ui::info(nomeInimigo + " enviou " + timeInimigo[i].nome + "!");
                    }
                    break;
                }
            }
            if (!achou) {
                dinheiroGanho = dinheiroPorVitoria(timeInimigo, recompensaTreinador);
                jogador.dinheiro += dinheiroGanho;
                jogador.batalhasVencidas++;
                ui::sucesso("Voce venceu! Recebeu P$ " + std::to_string(dinheiroGanho) + ".");
                return Resultado::VitoriaJogador;
            }
            continue;
        }

        mostrarBarras(meu, inimigo, descInimigo);

        std::vector<std::string> opcoes = {"Atacar", "Trocar Pokemon", "Usar item"};
        if (selvagem && permitirFuga) opcoes.push_back("Fugir");

        int acao = ui::menu("Acoes", opcoes);

        bool turnoUsado = false;
        if (acao == 1) {
            // Atacar: escolher ataque
            ui::subtitulo("Ataques de " + meu.nome);
            for (size_t i = 0; i < meu.ataques.size(); i++) {
                const auto& a = meu.ataques[i];
                std::cout << "  " << (i + 1) << ") " << a.nome
                          << " [" << nomeTipo(a.tipo) << "]"
                          << " Pot." << a.poder
                          << " PP " << a.pp << "/" << a.ppMax << "\n";
            }
            std::cout << "  0) Voltar\n";
            int op = ui::lerOpcao(0, static_cast<int>(meu.ataques.size()));
            if (op == 0) continue;
            Ataque& chosen = meu.ataques[op - 1];
            if (chosen.pp <= 0) {
                ui::aviso("Sem PP nesse ataque.");
                continue;
            }
            // Decide ordem por velocidade
            bool jogadorPrimeiro = meu.velocidade >= inimigo.velocidade;
            // Em empate, jogador primeiro.
            if (jogadorPrimeiro) {
                aplicarAtaque(meu, inimigo, chosen, true);
                if (!inimigo.desmaiado()) {
                    int idxA = acaoInimigo(inimigo, meu);
                    aplicarAtaque(inimigo, meu, inimigo.ataques[idxA], false);
                }
            } else {
                int idxA = acaoInimigo(inimigo, meu);
                aplicarAtaque(inimigo, meu, inimigo.ataques[idxA], false);
                if (!meu.desmaiado()) {
                    aplicarAtaque(meu, inimigo, chosen, true);
                }
            }
            turnoUsado = true;
        } else if (acao == 2) {
            // Trocar
            int novo = escolherPokemonTime(jogador, idxJogador, false);
            if (novo < 0) continue;
            ui::info("Voce trocou " + meu.nome + " por " + jogador.time[novo].nome + "!");
            idxJogador = novo;
            // Inimigo aproveita o turno
            int idxA = acaoInimigo(inimigo, jogador.time[idxJogador]);
            aplicarAtaque(inimigo, jogador.time[idxJogador], inimigo.ataques[idxA], false);
            turnoUsado = true;
        } else if (acao == 3) {
            bool gastouTurno = usarItem(jogador, meu, inimigo, selvagem, capturado);
            if (capturado) {
                jogador.pokemonsCapturados++;
                Pokemon adicionar = inimigo;
                pkmn::curaCompleta(adicionar);
                if (jogador::adicionarAoTime(jogador, adicionar)) {
                    ui::sucesso(adicionar.nome + " entrou no seu time!");
                } else {
                    ui::info("Seu time esta cheio. " + adicionar.nome
                             + " foi enviado ao deposito (descartado nesta versao).");
                }
                return Resultado::Capturado;
            }
            if (gastouTurno) {
                int idxA = acaoInimigo(inimigo, meu);
                aplicarAtaque(inimigo, meu, inimigo.ataques[idxA], false);
                turnoUsado = true;
            }
        } else if (acao == 4) {
            // Fugir (so selvagem)
            int chance = 50 + (meu.velocidade - inimigo.velocidade);
            if (chance < 20) chance = 20;
            if (chance > 95) chance = 95;
            if (rng(1, 100) <= chance) {
                ui::sucesso("Voce fugiu da batalha!");
                return Resultado::Fugiu;
            } else {
                ui::aviso("Nao conseguiu fugir!");
                int idxA = acaoInimigo(inimigo, meu);
                aplicarAtaque(inimigo, meu, inimigo.ataques[idxA], false);
                turnoUsado = true;
            }
        }

        (void)turnoUsado; // evita warning de unused
    }
}

Resultado contraSelvagem(Jogador& jogador, Pokemon selvagem,
                         const std::string& localDescricao) {
    if (jogador.time.empty()) {
        ui::erro("Voce nao tem nenhum Pokemon para batalhar!");
        return Resultado::DerrotaJogador;
    }
    if (jogador::todoTimeDesmaiado(jogador)) {
        ui::erro("Todo o seu time esta desmaiado!");
        return Resultado::DerrotaJogador;
    }
    ui::titulo("Um " + selvagem.nome + " selvagem apareceu!");
    std::vector<Pokemon> time = {selvagem};
    int xp = 0, dinheiro = 0;
    Resultado r = loopBatalha(jogador, time, "Selvagem",
                              true, true, localDescricao,
                              xp, dinheiro, 0);
    return r;
}

Resultado contraTreinador(Jogador& jogador, std::vector<Pokemon> timeInimigo,
                          const std::string& nomeInimigo,
                          const std::string& fala,
                          int recompensa) {
    if (jogador.time.empty() || jogador::todoTimeDesmaiado(jogador)) {
        ui::erro("Voce nao tem condicoes de batalhar!");
        return Resultado::DerrotaJogador;
    }
    ui::titulo("Treinador " + nomeInimigo + " desafia voce!");
    if (!fala.empty()) ui::falar(nomeInimigo, fala);
    if (!timeInimigo.empty()) {
        ui::info(nomeInimigo + " enviou " + timeInimigo[0].nome + "!");
    }
    int xp = 0, dinheiro = 0;
    return loopBatalha(jogador, timeInimigo, nomeInimigo,
                       false, false, "Treinador " + nomeInimigo,
                       xp, dinheiro, recompensa);
}

}
