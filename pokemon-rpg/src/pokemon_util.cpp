#include "pokemon_util.h"
#include "dados.h"
#include "ui.h"

#include <algorithm>
#include <iostream>
#include <sstream>

namespace pkmn {

void recalcularAtributos(Pokemon& p) {
    int hpAntigo = p.hpMax;
    p.hpMax     = std::max(10, p.hpMax + 3);
    p.ataque   += 2;
    p.defesa   += 2;
    p.velocidade += 1;
    // Cura proporcional ao ganho
    p.hp += (p.hpMax - hpAntigo);
    if (p.hp > p.hpMax) p.hp = p.hpMax;
}

bool tentarEvoluir(Pokemon& p) {
    if (p.evoluiPara.empty()) return false;
    if (p.nivel < p.nivelEvolucao) return false;

    ui::sucesso(p.nome + " esta evoluindo...!");
    ui::pausa(400);

    // Salva HP/PP atuais como referencia.
    int xpAtual = p.xp;
    int xpProx = p.xpProxNivel;
    int nivel = p.nivel;

    Pokemon novo = dados::criarPokemon(p.evoluiPara, nivel);
    novo.xp = xpAtual;
    novo.xpProxNivel = xpProx;
    // Mantem HP proporcional
    double razao = static_cast<double>(p.hp) / std::max(1, p.hpMax);
    novo.hp = std::max(1, static_cast<int>(novo.hpMax * razao));

    p = novo;
    ui::sucesso("Parabens! Evoluiu para " + p.nome + "!");
    ui::pausa(400);
    return true;
}

void ganharXP(Pokemon& p, int xp) {
    if (p.desmaiado()) return;
    p.xp += xp;
    ui::info(p.nome + " ganhou " + std::to_string(xp) + " XP.");
    while (p.xp >= p.xpProxNivel && p.nivel < 100) {
        p.xp -= p.xpProxNivel;
        p.nivel++;
        recalcularAtributos(p);
        p.xpProxNivel = 50 + p.nivel * 20;
        ui::sucesso(p.nome + " subiu para o nivel " + std::to_string(p.nivel) + "!");
        tentarEvoluir(p);
    }
}

void curaCompleta(Pokemon& p) {
    p.hp = p.hpMax;
    for (auto& a : p.ataques) a.pp = a.ppMax;
}

void curarHP(Pokemon& p, int valor) {
    p.hp += valor;
    if (p.hp > p.hpMax) p.hp = p.hpMax;
}

std::string resumoCurto(const Pokemon& p) {
    std::stringstream ss;
    ss << p.nome << " Lv." << p.nivel
       << " (HP " << p.hp << "/" << p.hpMax << ", "
       << nomeTipo(p.tipo);
    if (p.temDoisTipos) ss << "/" << nomeTipo(p.tipoSecundario);
    ss << ")";
    return ss.str();
}

void mostrarFicha(const Pokemon& p) {
    ui::subtitulo("Ficha: " + p.nome);
    std::cout << "  Nivel: " << p.nivel
              << " (XP " << p.xp << "/" << p.xpProxNivel << ")\n";
    std::cout << "  Tipo: " << nomeTipo(p.tipo);
    if (p.temDoisTipos) std::cout << " / " << nomeTipo(p.tipoSecundario);
    std::cout << "\n";
    std::cout << "  HP: " << p.hp << "/" << p.hpMax << "\n";
    std::cout << "  Ataque: " << p.ataque
              << "  Defesa: " << p.defesa
              << "  Velocidade: " << p.velocidade << "\n";
    if (!p.evoluiPara.empty())
        std::cout << "  Evolui para " << p.evoluiPara
                  << " no nivel " << p.nivelEvolucao << "\n";
    std::cout << "  Ataques:\n";
    for (size_t i = 0; i < p.ataques.size(); i++) {
        const auto& a = p.ataques[i];
        std::cout << "   " << (i + 1) << ") " << a.nome
                  << " [" << nomeTipo(a.tipo) << "]"
                  << " Pot." << a.poder
                  << " Prec." << a.precisao
                  << " PP " << a.pp << "/" << a.ppMax << "\n";
    }
}

}
