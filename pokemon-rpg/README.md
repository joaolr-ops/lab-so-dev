# Pokemon Console RPG

RPG de console em **C++** inspirado em Pokemon Fire Red. Implementa exploracao,
batalhas por turnos, captura, progressao por nivel/evolucao, sistema de itens,
loja, ginasios e modo historia completo (8 ginasios + Liga).

> Pasta `pokemon-rpg/` dentro do repositorio `lab-so-dev`. Projeto da disciplina
> de Programacao.

---

## Como compilar e jogar

Pre-requisitos: `g++` com suporte a C++17 e `make`.

```bash
cd pokemon-rpg
make            # compila em build/ e gera o executavel ./pokemon
make run        # compila e ja executa
make clean      # remove os binarios
```

Tambem e possivel compilar manualmente sem `make`:

```bash
cd pokemon-rpg
g++ -std=c++17 -Wall -Wextra -Iinclude src/*.cpp -o pokemon
./pokemon
```

Controles: o jogo e totalmente baseado em texto. Em cada menu, digite o
**numero** da opcao desejada e pressione ENTER.

---

## Estrutura do projeto

```
pokemon-rpg/
├── Makefile
├── README.md
├── include/
│   ├── tipos.h           # enums Tipo, structs Pokemon/Item/Jogador/Insignia/Ataque
│   ├── ui.h              # helpers de console (menu, lerOpcao, narrar, etc.)
│   ├── dados.h           # fabrica de Pokemons, itens e dados das rotas
│   ├── pokemon_util.h    # XP, evolucao, cura, ficha
│   ├── jogador.h         # operacoes sobre o time e mochila
│   ├── batalha.h         # sistema de batalha contra selvagens e treinadores
│   ├── mundo.h           # rotas, cidades, ginasios, loja, centro pokemon
│   └── historia.h        # introducao, capitulos, creditos, game over
├── src/
│   ├── tipos.cpp         # tabela de vantagens de tipo
│   ├── ui.cpp
│   ├── dados.cpp         # base de dados de especies, ataques, lojas
│   ├── pokemon_util.cpp
│   ├── jogador.cpp
│   ├── batalha.cpp       # turnos, calculo de dano (STAB, critico, vantagem),
│   │                     # acao do inimigo, captura, fuga
│   ├── mundo.cpp         # eventos aleatorios em rotas, treinadores, ginasios
│   ├── historia.cpp      # capitulos sequenciais, rival, campea final
│   └── main.cpp          # ponto de entrada e menu principal
└── build/                # arquivos objeto (gerado pelo make)
```

---

## Sistemas implementados

### Jogador

- Nome, time de Pokemons (vetor, ate 6), dinheiro, mochila e insignias.
- Captura, batalhas vencidas e capitulo atual sao acompanhados.

### Pokemon

- 25+ especies cadastradas, com tipos primario e secundario, atributos
  (HP, Ataque, Defesa, Velocidade), nivel, XP e lista de ataques.
- Cada Pokemon possui ate 4 ataques com tipo, poder, precisao e PP.
- Evolucao automatica ao atingir o nivel correto (ex: Bulbassauro → Ivyssauro
  → Venussauro). Atributos sao recalculados.

### Tipos e vantagens

- Tabela de vantagens (`multiplicadorTipo`) cobre Fogo, Agua, Planta,
  Eletrico, Pedra, Voador, Psiquico, Lutador, Veneno, Fantasma, Dragao e
  Normal, com fatores 0x / 0.5x / 1x / 2x.
- Inclui imunidades classicas (Normal/Lutador → Fantasma).

### Sistema de batalha

- Turnos: ordem decidida pela velocidade.
- Acoes do jogador: **Atacar**, **Trocar Pokemon**, **Usar item**, **Fugir**
  (apenas selvagens), **Capturar** (via Pokebola na mochila).
- Calculo de dano usa formula classica simplificada:
  `((2*N/5+2)*Pot*A/D)/50 + 2`, multiplicada por STAB (1.5x quando o tipo do
  ataque coincide com o do atacante), vantagem de tipo, fator aleatorio
  (0.85–1.0) e chance de critico (1/16).
- IA inimiga escolhe o ataque com maior dano esperado contra o Pokemon ativo.
- Vitoria distribui XP (sobe niveis, evolui) e dinheiro.

### Captura

- Apenas em Pokemon selvagens.
- Chance baseada em: taxa de captura da especie, tipo de Pokebola
  (Pokebola, Super Bola, Ultra Bola) e razao de HP atual do alvo.
- Animacao de 3 chacoalhadas usando `rand()`.

### Itens e loja

- Pocao (30 HP), Super Pocao (80 HP), Reviver (50% HP), Pokebola, Super Bola,
  Ultra Bola, Antidoto.
- Comprados na Loja com dinheiro do jogador.
- Encontrados como recompensa em rotas.

### Mundo e exploracao

- 6 rotas com pool de Pokemons selvagens e faixa de niveis propria.
- Cada passo na rota dispara um evento aleatorio:
  encontro selvagem, treinador, item ou nada.
- Cidades possuem Centro Pokemon (cura completa), Loja e (algumas) Ginasio.
- Ginasios sao desbloqueados em ordem: voce so pode desafiar o ginasio
  correspondente ao numero atual de insignias.

### Historia (modo principal)

- Introducao com Professor Carvalho e escolha de Pokemon inicial
  (Bulbassauro / Charmander / Squirtle).
- Encontro inicial com o rival **Gary**, com tipo de Pokemon que tem
  vantagem contra a sua escolha.
- 8 capitulos, cada um com uma cidade e um ginasio
  (Brock, Misty, Surge, Erika, Koga, Sabrina, Blaine, Giovanni).
- Rival reaparece em capitulos chave com time mais forte.
- Climax: Liga Pokemon contra a Campea Lance.
- Tela de creditos final.

### Game over

- Se todo o time desmaiar fora de uma batalha de historia critica, o jogador
  acorda no Centro Pokemon, perde 25% do dinheiro e o time e curado.

---

## Estruturas de programacao usadas (requisito da disciplina)

- Variaveis (todos os modulos)
- Entrada/saida com `std::cin`/`std::cout` (`src/ui.cpp`, `src/main.cpp`)
- Operadores aritmeticos, relacionais e logicos (calculo de dano, condicoes
  de batalha, eventos)
- Estruturas condicionais `if/else` (`src/tipos.cpp`, `src/batalha.cpp`,
  `src/mundo.cpp`, etc.)
- Estruturas de repeticao:
  - `while` (`src/batalha.cpp` no loop principal de batalha)
  - `do/while` — substituida por `while(true)` com `break`, mas presente em
    `src/ui.cpp::lerOpcao` (loop ate entrada valida)
  - `for` (varias iteracoes em vetores: `src/jogador.cpp`, `src/batalha.cpp`)
- Funcoes (todos os modulos sao compostos por funcoes)
- Vetores `std::vector` (time, mochila, ataques, ginasios)
- Structs (`Pokemon`, `Ataque`, `Item`, `Insignia`, `Jogador`,
  `DadosGinasio`, `Capitulo`, `Especie`)
- Geracao aleatoria com `rand()` / `std::srand` (encontros, dano,
  criticos, captura)

---

## Sistema de decisao

As escolhas do jogador impactam:

- **Pokemon inicial**: define o time inicial e o tipo do primeiro rival.
- **Ordem de exploracao**: ginasios bloqueados ate cumprir requisitos;
  rotas podem ser repetidas para grindar XP.
- **Dificuldade dinamica**: usar dinheiro em Pocoes/Pokebolas vs guardar
  para Ultra Bolas.
- **Time**: capturar ou nao, e quais Pokemons evoluir.

---

## Expansoes futuras

- Salvar/carregar progresso em arquivo.
- Mapa visual com SFML/SDL.
- Multiplayer local (turnos alternados).
- Sistema de status (envenenamento, queimadura, sono) com efeitos por turno.
- PC Pokemon real (deposito quando o time esta cheio).

---

## Creditos

- Disciplina: Programacao
- Equipe: (preencher nomes dos alunos)
- Professor: (preencher nome do professor)
- Engine: C++ puro (console)
