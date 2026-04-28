#include "dados.h"
#include "pokemon_util.h"

#include <algorithm>
#include <cstdlib>

namespace dados {

// Helpers internos
static Ataque criarAtaque(const std::string& nome, Tipo tipo, int poder, int precisao, int pp) {
    Ataque a;
    a.nome = nome;
    a.tipo = tipo;
    a.poder = poder;
    a.precisao = precisao;
    a.ppMax = pp;
    a.pp = pp;
    return a;
}

// "Especie": dados base do Pokemon antes de aplicar nivel.
struct Especie {
    std::string nome;
    Tipo tipo;
    Tipo tipoSecundario;
    bool temDoisTipos;
    int hpBase;
    int atkBase;
    int defBase;
    int velBase;
    int taxaCaptura;
    std::string evoluiPara;
    int nivelEvolucao;
    std::vector<Ataque> ataquesIniciais;
};

static Especie especiePor(const std::string& nome) {
    if (nome == "Bulbassauro") {
        Especie e;
        e.nome = "Bulbassauro";
        e.tipo = Tipo::Planta;
        e.tipoSecundario = Tipo::Veneno;
        e.temDoisTipos = true;
        e.hpBase = 45; e.atkBase = 49; e.defBase = 49; e.velBase = 45;
        e.taxaCaptura = 45;
        e.evoluiPara = "Ivyssauro";
        e.nivelEvolucao = 16;
        e.ataquesIniciais = {
            criarAtaque("Investida", Tipo::Normal, 40, 100, 35),
            criarAtaque("Chicote de Vinhas", Tipo::Planta, 45, 100, 25),
            criarAtaque("Folha Navalha", Tipo::Planta, 55, 95, 25),
        };
        return e;
    }
    if (nome == "Ivyssauro") {
        Especie e;
        e.nome = "Ivyssauro";
        e.tipo = Tipo::Planta;
        e.tipoSecundario = Tipo::Veneno;
        e.temDoisTipos = true;
        e.hpBase = 60; e.atkBase = 62; e.defBase = 63; e.velBase = 60;
        e.taxaCaptura = 45;
        e.evoluiPara = "Venussauro";
        e.nivelEvolucao = 32;
        e.ataquesIniciais = {
            criarAtaque("Folha Navalha", Tipo::Planta, 55, 95, 25),
            criarAtaque("Chicote de Vinhas", Tipo::Planta, 45, 100, 25),
            criarAtaque("Investida Tox.", Tipo::Veneno, 50, 100, 20),
        };
        return e;
    }
    if (nome == "Venussauro") {
        Especie e;
        e.nome = "Venussauro";
        e.tipo = Tipo::Planta;
        e.tipoSecundario = Tipo::Veneno;
        e.temDoisTipos = true;
        e.hpBase = 80; e.atkBase = 82; e.defBase = 83; e.velBase = 80;
        e.taxaCaptura = 45;
        e.evoluiPara = "";
        e.nivelEvolucao = 0;
        e.ataquesIniciais = {
            criarAtaque("Lamina Solar",  Tipo::Planta, 80, 95, 15),
            criarAtaque("Folha Magica",  Tipo::Planta, 60, 100, 20),
            criarAtaque("Investida Tox.", Tipo::Veneno, 50, 100, 20),
            criarAtaque("Tackle Pesado", Tipo::Normal, 60, 100, 20),
        };
        return e;
    }
    if (nome == "Charmander") {
        Especie e;
        e.nome = "Charmander";
        e.tipo = Tipo::Fogo;
        e.tipoSecundario = Tipo::Fogo;
        e.temDoisTipos = false;
        e.hpBase = 39; e.atkBase = 52; e.defBase = 43; e.velBase = 65;
        e.taxaCaptura = 45;
        e.evoluiPara = "Charmeleon";
        e.nivelEvolucao = 16;
        e.ataquesIniciais = {
            criarAtaque("Arranhao", Tipo::Normal, 40, 100, 35),
            criarAtaque("Brasa", Tipo::Fogo, 40, 100, 25),
            criarAtaque("Garra de Fogo", Tipo::Fogo, 60, 95, 20),
        };
        return e;
    }
    if (nome == "Charmeleon") {
        Especie e;
        e.nome = "Charmeleon";
        e.tipo = Tipo::Fogo;
        e.tipoSecundario = Tipo::Fogo;
        e.temDoisTipos = false;
        e.hpBase = 58; e.atkBase = 64; e.defBase = 58; e.velBase = 80;
        e.taxaCaptura = 45;
        e.evoluiPara = "Charizard";
        e.nivelEvolucao = 36;
        e.ataquesIniciais = {
            criarAtaque("Garra de Fogo", Tipo::Fogo, 60, 95, 20),
            criarAtaque("Brasa", Tipo::Fogo, 40, 100, 25),
            criarAtaque("Arranhao", Tipo::Normal, 40, 100, 35),
        };
        return e;
    }
    if (nome == "Charizard") {
        Especie e;
        e.nome = "Charizard";
        e.tipo = Tipo::Fogo;
        e.tipoSecundario = Tipo::Voador;
        e.temDoisTipos = true;
        e.hpBase = 78; e.atkBase = 84; e.defBase = 78; e.velBase = 100;
        e.taxaCaptura = 45;
        e.evoluiPara = "";
        e.nivelEvolucao = 0;
        e.ataquesIniciais = {
            criarAtaque("Lanca-Chamas", Tipo::Fogo, 90, 100, 15),
            criarAtaque("Asa de Aco", Tipo::Voador, 70, 100, 20),
            criarAtaque("Garra de Fogo", Tipo::Fogo, 60, 95, 20),
            criarAtaque("Investida", Tipo::Normal, 40, 100, 35),
        };
        return e;
    }
    if (nome == "Squirtle") {
        Especie e;
        e.nome = "Squirtle";
        e.tipo = Tipo::Agua;
        e.tipoSecundario = Tipo::Agua;
        e.temDoisTipos = false;
        e.hpBase = 44; e.atkBase = 48; e.defBase = 65; e.velBase = 43;
        e.taxaCaptura = 45;
        e.evoluiPara = "Wartortle";
        e.nivelEvolucao = 16;
        e.ataquesIniciais = {
            criarAtaque("Investida", Tipo::Normal, 40, 100, 35),
            criarAtaque("Jato d'Agua", Tipo::Agua, 40, 100, 25),
            criarAtaque("Bolha", Tipo::Agua, 40, 100, 30),
        };
        return e;
    }
    if (nome == "Wartortle") {
        Especie e;
        e.nome = "Wartortle";
        e.tipo = Tipo::Agua;
        e.tipoSecundario = Tipo::Agua;
        e.temDoisTipos = false;
        e.hpBase = 59; e.atkBase = 63; e.defBase = 80; e.velBase = 58;
        e.taxaCaptura = 45;
        e.evoluiPara = "Blastoise";
        e.nivelEvolucao = 36;
        e.ataquesIniciais = {
            criarAtaque("Jato d'Agua", Tipo::Agua, 40, 100, 25),
            criarAtaque("Bolha", Tipo::Agua, 40, 100, 30),
            criarAtaque("Investida", Tipo::Normal, 40, 100, 35),
        };
        return e;
    }
    if (nome == "Blastoise") {
        Especie e;
        e.nome = "Blastoise";
        e.tipo = Tipo::Agua;
        e.tipoSecundario = Tipo::Agua;
        e.temDoisTipos = false;
        e.hpBase = 79; e.atkBase = 83; e.defBase = 100; e.velBase = 78;
        e.taxaCaptura = 45;
        e.evoluiPara = "";
        e.nivelEvolucao = 0;
        e.ataquesIniciais = {
            criarAtaque("Hidrobomba", Tipo::Agua, 95, 90, 10),
            criarAtaque("Jato d'Agua", Tipo::Agua, 40, 100, 25),
            criarAtaque("Investida", Tipo::Normal, 40, 100, 35),
            criarAtaque("Mordida", Tipo::Normal, 60, 100, 20),
        };
        return e;
    }
    if (nome == "Pidgey") {
        Especie e;
        e.nome = "Pidgey";
        e.tipo = Tipo::Voador;
        e.tipoSecundario = Tipo::Normal;
        e.temDoisTipos = true;
        e.hpBase = 40; e.atkBase = 45; e.defBase = 40; e.velBase = 56;
        e.taxaCaptura = 200;
        e.evoluiPara = "Pidgeotto";
        e.nivelEvolucao = 18;
        e.ataquesIniciais = {
            criarAtaque("Investida", Tipo::Normal, 40, 100, 35),
            criarAtaque("Bater de Asas", Tipo::Voador, 40, 100, 35),
        };
        return e;
    }
    if (nome == "Pidgeotto") {
        Especie e;
        e.nome = "Pidgeotto";
        e.tipo = Tipo::Voador;
        e.tipoSecundario = Tipo::Normal;
        e.temDoisTipos = true;
        e.hpBase = 63; e.atkBase = 60; e.defBase = 55; e.velBase = 71;
        e.taxaCaptura = 120;
        e.evoluiPara = "";
        e.nivelEvolucao = 0;
        e.ataquesIniciais = {
            criarAtaque("Bater de Asas", Tipo::Voador, 40, 100, 35),
            criarAtaque("Investida", Tipo::Normal, 40, 100, 35),
            criarAtaque("Bicada", Tipo::Voador, 60, 100, 20),
        };
        return e;
    }
    if (nome == "Rattata") {
        Especie e;
        e.nome = "Rattata";
        e.tipo = Tipo::Normal;
        e.tipoSecundario = Tipo::Normal;
        e.temDoisTipos = false;
        e.hpBase = 30; e.atkBase = 56; e.defBase = 35; e.velBase = 72;
        e.taxaCaptura = 255;
        e.evoluiPara = "Raticate";
        e.nivelEvolucao = 20;
        e.ataquesIniciais = {
            criarAtaque("Investida", Tipo::Normal, 40, 100, 35),
            criarAtaque("Mordida", Tipo::Normal, 60, 100, 20),
        };
        return e;
    }
    if (nome == "Raticate") {
        Especie e;
        e.nome = "Raticate";
        e.tipo = Tipo::Normal;
        e.tipoSecundario = Tipo::Normal;
        e.temDoisTipos = false;
        e.hpBase = 55; e.atkBase = 81; e.defBase = 60; e.velBase = 97;
        e.taxaCaptura = 127;
        e.evoluiPara = "";
        e.nivelEvolucao = 0;
        e.ataquesIniciais = {
            criarAtaque("Mordida", Tipo::Normal, 60, 100, 20),
            criarAtaque("Hipercolmilho", Tipo::Normal, 80, 90, 15),
        };
        return e;
    }
    if (nome == "Caterpie") {
        Especie e;
        e.nome = "Caterpie";
        e.tipo = Tipo::Planta;
        e.tipoSecundario = Tipo::Planta;
        e.temDoisTipos = false;
        e.hpBase = 45; e.atkBase = 30; e.defBase = 35; e.velBase = 45;
        e.taxaCaptura = 255;
        e.evoluiPara = "";
        e.nivelEvolucao = 0;
        e.ataquesIniciais = {
            criarAtaque("Investida", Tipo::Normal, 40, 100, 35),
            criarAtaque("Pulve. Sono", Tipo::Planta, 30, 90, 20),
        };
        return e;
    }
    if (nome == "Pikachu") {
        Especie e;
        e.nome = "Pikachu";
        e.tipo = Tipo::Eletrico;
        e.tipoSecundario = Tipo::Eletrico;
        e.temDoisTipos = false;
        e.hpBase = 35; e.atkBase = 55; e.defBase = 40; e.velBase = 90;
        e.taxaCaptura = 190;
        e.evoluiPara = "Raichu";
        e.nivelEvolucao = 22;
        e.ataquesIniciais = {
            criarAtaque("Choque do Trovao", Tipo::Eletrico, 40, 100, 30),
            criarAtaque("Investida", Tipo::Normal, 40, 100, 35),
            criarAtaque("Trovao Rapido", Tipo::Eletrico, 60, 100, 20),
        };
        return e;
    }
    if (nome == "Raichu") {
        Especie e;
        e.nome = "Raichu";
        e.tipo = Tipo::Eletrico;
        e.tipoSecundario = Tipo::Eletrico;
        e.temDoisTipos = false;
        e.hpBase = 60; e.atkBase = 90; e.defBase = 55; e.velBase = 110;
        e.taxaCaptura = 75;
        e.evoluiPara = "";
        e.nivelEvolucao = 0;
        e.ataquesIniciais = {
            criarAtaque("Trovao", Tipo::Eletrico, 90, 100, 10),
            criarAtaque("Trovao Rapido", Tipo::Eletrico, 60, 100, 20),
            criarAtaque("Investida", Tipo::Normal, 40, 100, 35),
        };
        return e;
    }
    if (nome == "Geodude") {
        Especie e;
        e.nome = "Geodude";
        e.tipo = Tipo::Pedra;
        e.tipoSecundario = Tipo::Pedra;
        e.temDoisTipos = false;
        e.hpBase = 40; e.atkBase = 80; e.defBase = 100; e.velBase = 20;
        e.taxaCaptura = 255;
        e.evoluiPara = "Graveler";
        e.nivelEvolucao = 25;
        e.ataquesIniciais = {
            criarAtaque("Investida", Tipo::Normal, 40, 100, 35),
            criarAtaque("Lanca de Pedra", Tipo::Pedra, 60, 90, 15),
            criarAtaque("Endurecer", Tipo::Pedra, 0, 100, 30),
        };
        return e;
    }
    if (nome == "Graveler") {
        Especie e;
        e.nome = "Graveler";
        e.tipo = Tipo::Pedra;
        e.tipoSecundario = Tipo::Pedra;
        e.temDoisTipos = false;
        e.hpBase = 55; e.atkBase = 95; e.defBase = 115; e.velBase = 35;
        e.taxaCaptura = 120;
        e.evoluiPara = "";
        e.nivelEvolucao = 0;
        e.ataquesIniciais = {
            criarAtaque("Lanca de Pedra", Tipo::Pedra, 60, 90, 15),
            criarAtaque("Investida", Tipo::Normal, 40, 100, 35),
            criarAtaque("Terremoto Leve", Tipo::Pedra, 75, 100, 10),
        };
        return e;
    }
    if (nome == "Machop") {
        Especie e;
        e.nome = "Machop";
        e.tipo = Tipo::Lutador;
        e.tipoSecundario = Tipo::Lutador;
        e.temDoisTipos = false;
        e.hpBase = 70; e.atkBase = 80; e.defBase = 50; e.velBase = 35;
        e.taxaCaptura = 180;
        e.evoluiPara = "Machoke";
        e.nivelEvolucao = 28;
        e.ataquesIniciais = {
            criarAtaque("Soco", Tipo::Lutador, 40, 100, 25),
            criarAtaque("Chute Baixo", Tipo::Lutador, 60, 100, 20),
        };
        return e;
    }
    if (nome == "Machoke") {
        Especie e;
        e.nome = "Machoke";
        e.tipo = Tipo::Lutador;
        e.tipoSecundario = Tipo::Lutador;
        e.temDoisTipos = false;
        e.hpBase = 80; e.atkBase = 100; e.defBase = 70; e.velBase = 45;
        e.taxaCaptura = 90;
        e.evoluiPara = "";
        e.nivelEvolucao = 0;
        e.ataquesIniciais = {
            criarAtaque("Chute Baixo", Tipo::Lutador, 60, 100, 20),
            criarAtaque("Soco Karate", Tipo::Lutador, 50, 100, 25),
            criarAtaque("Submissao", Tipo::Lutador, 80, 80, 25),
        };
        return e;
    }
    if (nome == "Abra") {
        Especie e;
        e.nome = "Abra";
        e.tipo = Tipo::Psiquico;
        e.tipoSecundario = Tipo::Psiquico;
        e.temDoisTipos = false;
        e.hpBase = 25; e.atkBase = 20; e.defBase = 15; e.velBase = 90;
        e.taxaCaptura = 200;
        e.evoluiPara = "Kadabra";
        e.nivelEvolucao = 16;
        e.ataquesIniciais = {
            criarAtaque("Teleporte", Tipo::Psiquico, 0, 100, 20),
            criarAtaque("Confusao", Tipo::Psiquico, 50, 100, 25),
        };
        return e;
    }
    if (nome == "Kadabra") {
        Especie e;
        e.nome = "Kadabra";
        e.tipo = Tipo::Psiquico;
        e.tipoSecundario = Tipo::Psiquico;
        e.temDoisTipos = false;
        e.hpBase = 40; e.atkBase = 35; e.defBase = 30; e.velBase = 105;
        e.taxaCaptura = 100;
        e.evoluiPara = "";
        e.nivelEvolucao = 0;
        e.ataquesIniciais = {
            criarAtaque("Confusao", Tipo::Psiquico, 50, 100, 25),
            criarAtaque("Psicoraio", Tipo::Psiquico, 65, 100, 20),
        };
        return e;
    }
    if (nome == "Gastly") {
        Especie e;
        e.nome = "Gastly";
        e.tipo = Tipo::Fantasma;
        e.tipoSecundario = Tipo::Veneno;
        e.temDoisTipos = true;
        e.hpBase = 30; e.atkBase = 35; e.defBase = 30; e.velBase = 80;
        e.taxaCaptura = 190;
        e.evoluiPara = "Haunter";
        e.nivelEvolucao = 25;
        e.ataquesIniciais = {
            criarAtaque("Lambida", Tipo::Fantasma, 30, 100, 30),
            criarAtaque("Bola Sombria", Tipo::Fantasma, 60, 100, 15),
            criarAtaque("Pulve. Toxica", Tipo::Veneno, 30, 90, 20),
        };
        return e;
    }
    if (nome == "Haunter") {
        Especie e;
        e.nome = "Haunter";
        e.tipo = Tipo::Fantasma;
        e.tipoSecundario = Tipo::Veneno;
        e.temDoisTipos = true;
        e.hpBase = 45; e.atkBase = 50; e.defBase = 45; e.velBase = 95;
        e.taxaCaptura = 90;
        e.evoluiPara = "";
        e.nivelEvolucao = 0;
        e.ataquesIniciais = {
            criarAtaque("Bola Sombria", Tipo::Fantasma, 60, 100, 15),
            criarAtaque("Lambida", Tipo::Fantasma, 30, 100, 30),
            criarAtaque("Pesadelo", Tipo::Fantasma, 75, 100, 10),
        };
        return e;
    }
    if (nome == "Dratini") {
        Especie e;
        e.nome = "Dratini";
        e.tipo = Tipo::Dragao;
        e.tipoSecundario = Tipo::Dragao;
        e.temDoisTipos = false;
        e.hpBase = 41; e.atkBase = 64; e.defBase = 45; e.velBase = 50;
        e.taxaCaptura = 45;
        e.evoluiPara = "Dragonair";
        e.nivelEvolucao = 30;
        e.ataquesIniciais = {
            criarAtaque("Investida", Tipo::Normal, 40, 100, 35),
            criarAtaque("Furia Dragao", Tipo::Dragao, 60, 100, 10),
        };
        return e;
    }
    if (nome == "Dragonair") {
        Especie e;
        e.nome = "Dragonair";
        e.tipo = Tipo::Dragao;
        e.tipoSecundario = Tipo::Dragao;
        e.temDoisTipos = false;
        e.hpBase = 61; e.atkBase = 84; e.defBase = 65; e.velBase = 70;
        e.taxaCaptura = 27;
        e.evoluiPara = "";
        e.nivelEvolucao = 0;
        e.ataquesIniciais = {
            criarAtaque("Furia Dragao", Tipo::Dragao, 60, 100, 10),
            criarAtaque("Pulso Dragao", Tipo::Dragao, 85, 100, 10),
            criarAtaque("Investida", Tipo::Normal, 40, 100, 35),
        };
        return e;
    }
    // Default: Pokemon "desconhecido" generico
    Especie e;
    e.nome = nome;
    e.tipo = Tipo::Normal;
    e.tipoSecundario = Tipo::Normal;
    e.temDoisTipos = false;
    e.hpBase = 40; e.atkBase = 40; e.defBase = 40; e.velBase = 40;
    e.taxaCaptura = 100;
    e.evoluiPara = "";
    e.nivelEvolucao = 0;
    e.ataquesIniciais = {
        criarAtaque("Investida", Tipo::Normal, 40, 100, 35),
    };
    return e;
}

Pokemon criarPokemon(const std::string& nome, int nivel) {
    Especie e = especiePor(nome);
    if (nivel < 1) nivel = 1;
    if (nivel > 100) nivel = 100;

    Pokemon p;
    p.nome = e.nome;
    p.tipo = e.tipo;
    p.tipoSecundario = e.tipoSecundario;
    p.temDoisTipos = e.temDoisTipos;
    p.nivel = nivel;
    p.xp = 0;
    p.xpProxNivel = 50 + nivel * 20;
    p.evoluiPara = e.evoluiPara;
    p.nivelEvolucao = e.nivelEvolucao;
    p.taxaCaptura = e.taxaCaptura;
    p.ataques = e.ataquesIniciais;

    // Atributos baseados em nivel + base
    p.hpMax     = e.hpBase + nivel * 3;
    p.hp        = p.hpMax;
    p.ataque    = e.atkBase + nivel * 2;
    p.defesa    = e.defBase + nivel * 2;
    p.velocidade= e.velBase + nivel * 1;

    return p;
}

std::vector<std::string> pokemonsDaRota(const std::string& rota) {
    if (rota == "Rota 1")
        return {"Pidgey", "Rattata", "Caterpie"};
    if (rota == "Rota 2")
        return {"Pidgey", "Rattata", "Pikachu", "Caterpie"};
    if (rota == "Rota 3")
        return {"Pidgey", "Geodude", "Machop"};
    if (rota == "Rota 4")
        return {"Geodude", "Machop", "Abra"};
    if (rota == "Rota 5")
        return {"Pidgey", "Gastly", "Abra"};
    if (rota == "Rota 6")
        return {"Gastly", "Haunter", "Dratini"};
    return {"Rattata", "Pidgey"};
}

int nivelMinimoDaRota(const std::string& rota) {
    if (rota == "Rota 1") return 2;
    if (rota == "Rota 2") return 4;
    if (rota == "Rota 3") return 8;
    if (rota == "Rota 4") return 14;
    if (rota == "Rota 5") return 20;
    if (rota == "Rota 6") return 28;
    return 2;
}

int nivelMaximoDaRota(const std::string& rota) {
    if (rota == "Rota 1") return 5;
    if (rota == "Rota 2") return 8;
    if (rota == "Rota 3") return 12;
    if (rota == "Rota 4") return 18;
    if (rota == "Rota 5") return 26;
    if (rota == "Rota 6") return 34;
    return 5;
}

std::vector<Item> catalogoLoja() {
    std::vector<Item> v;
    v.push_back(Item{TipoItem::Pocao,      "Pocao",       "Recupera 30 HP",       150,  1});
    v.push_back(Item{TipoItem::SuperPocao, "Super Pocao", "Recupera 80 HP",       400,  1});
    v.push_back(Item{TipoItem::Reviver,    "Reviver",     "Reanima Pokemon com 50% HP", 1500, 1});
    v.push_back(Item{TipoItem::Pokebola,   "Pokebola",    "Captura Pokemon (chance baixa)",      100,  1});
    v.push_back(Item{TipoItem::SuperBola,  "Super Bola",  "Captura Pokemon (chance media)",      300,  1});
    v.push_back(Item{TipoItem::UltraBola,  "Ultra Bola",  "Captura Pokemon (chance alta)",       800,  1});
    v.push_back(Item{TipoItem::Antidoto,   "Antidoto",    "Cura envenenamento (efeito narrativo)", 200,  1});
    return v;
}

Item criarItem(TipoItem tipo, int quantidade) {
    auto cat = catalogoLoja();
    for (auto& item : cat) {
        if (item.tipo == tipo) {
            item.quantidade = quantidade;
            return item;
        }
    }
    Item it;
    it.tipo = tipo;
    it.nome = "Item";
    it.preco = 0;
    it.quantidade = quantidade;
    return it;
}

}
