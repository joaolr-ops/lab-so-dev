#ifndef TIPOS_H
#define TIPOS_H

#include <string>
#include <vector>

// ----- Tipos elementais -----
enum class Tipo {
    Normal,
    Fogo,
    Agua,
    Planta,
    Eletrico,
    Pedra,
    Voador,
    Psiquico,
    Lutador,
    Veneno,
    Fantasma,
    Dragao
};

std::string nomeTipo(Tipo t);

// Multiplicador de dano (vantagem de tipo)
double multiplicadorTipo(Tipo atacante, Tipo defensor);

// ----- Ataques -----
struct Ataque {
    std::string nome;
    Tipo tipo;
    int poder;       // potencia base
    int precisao;    // 0-100
    int ppMax;       // numero de usos
    int pp;          // pp atual
};

// ----- Pokemon -----
struct Pokemon {
    std::string nome;
    Tipo tipo;
    Tipo tipoSecundario;     // pode ser igual ao primario se nao tiver
    bool temDoisTipos;

    int hpMax;
    int hp;
    int ataque;
    int defesa;
    int velocidade;

    int nivel;
    int xp;
    int xpProxNivel;

    std::vector<Ataque> ataques;

    // Evolucao
    std::string evoluiPara;  // vazio se nao evolui
    int nivelEvolucao;       // nivel necessario

    // Sobre captura
    int taxaCaptura;         // 1-255 (estilo classico)

    bool desmaiado() const { return hp <= 0; }
};

// ----- Itens -----
enum class TipoItem {
    Pocao,
    SuperPocao,
    Reviver,
    Pokebola,
    SuperBola,
    UltraBola,
    Antidoto
};

struct Item {
    TipoItem tipo;
    std::string nome;
    std::string descricao;
    int preco;
    int quantidade;
};

// ----- Insignia -----
struct Insignia {
    std::string nome;
    std::string ginasio;
    std::string lider;
    Tipo tipo;
};

// ----- Jogador -----
struct Jogador {
    std::string nome;
    std::vector<Pokemon> time;        // ate 6
    std::vector<Item> mochila;
    int dinheiro;
    std::vector<Insignia> insignias;

    // Progresso da historia
    int capituloAtual;                // 0..N
    int rivaisDerrotados;
    int pokemonsCapturados;
    int batalhasVencidas;
};

#endif
