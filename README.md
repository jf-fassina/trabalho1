# Gaúcho PG - RPG Top-Down

**Repositório:** https://github.com/jf-fassina/trabalho1

![Tela do jogo](docs/showcase/screen_hud.png)

---

## Sumário

1. [Compilando](#compilando)
2. [Como Jogar](#como-jogar)
3. [Controles](#controles)
4. [Salvando](#salvando)
5. [Wiki do Jogo](#wiki-do-jogo)
6. [Diagramas UML](#diagramas-uml)
7. [Exemplos de Código](#exemplos-de-código)
8. [Sobre](#sobre)

---

# Compilando

O projeto foi feito com CMake, pois se mostra uma solução eficaz pra compilar em diferentes sistemas operacionais. As libs ( SDL3, SDL3_ttf e cereal ) já vêm junto em `lib/`, então não precisa instalar nada além de um compilador com C++17 e o CMake 3.20+.

```bash
    cmake --fresh -S . -B build
    cmake --build build
    ./build/RPG-Trabalho
```

A pasta `assets/` é copiada pro lado do executável no final do build, então dá pra rodar direto de dentro do `build/`.

Tem também umas flags pra abrir direto numa tela ( usei bastante pra testar ):

| Flag                  | O que faz                                    |
|-----------------------|----------------------------------------------|
| `--menu`              | abre na tela de título                       |
| `--demo`              | carrega o mapa de demonstração               |
| `--bag`               | abre com a mochila aberta                    |
| `--battle`            | abre uma batalha com os inimigos do mapa     |
| `--settings`          | abre as configurações ( `--tab N` pra aba )  |
| `--screenshot <path>` | desenha um frame, salva o print e fecha      |

---

# Como Jogar

Tu é um gaúcho andando por um mapa cheio de salas, cada uma com um tipo diferente: checkpoint, loja, sala normal ( com inimigos ), sala escondida e sala de chefe. O objetivo é ir passando pelas áreas, juntando item, ganhando XP e derrubando os chefes das lendas do pampa ( Lobisomem, Boitatá e o Lobisomem Alfa ).

- Anda pelo mapa, conversa com os NPCs e abre baú.
- Nas salas normais tem encontro com inimigo, a batalha é por turno e a ordem é pela velocidade ( `spe` ) de cada um.
- Nas lojas dá pra comprar e vender com o Mascate, o Bolicheiro e a Feirante.
- Nos checkpoints dá pra salvar e recuperar a vida.

> Ainda tá em desenvolvimento, então algumas partes ( batalha, loja, equipar item ) ainda estão pela metade.

---

# Controles

| Tecla                       | Ação                                 |
|-----------------------------|--------------------------------------|
| `W` `A` `S` `D`             | andar ( segurar continua andando )   |
| Setas                       | navegar nos menus                    |
| `Enter` / `Espaço` / `Z`    | confirmar / passar o diálogo         |
| `Esc` / `X`                 | voltar                               |
| `Q` / `E` ( ou `Tab` )      | aba anterior / próxima aba           |
| `I`                         | abrir e fechar a mochila             |
| Clique esquerdo             | atacar o tile clicado                |
| Clique direito              | interagir com o tile clicado         |

---

# Salvando

Só dá pra salvar nos checkpoints ( `CheckPointRoom` ), igual JRPG antigo. O save vai pra pasta `saves/`, um arquivo por slot.

O save tem dois formatos, e trocar entre eles é só trocar o `Serializer` passado pro `SaveManager`:

- `JsonSerializer` → `.json`, dá pra abrir e ler ( é o padrão )
- `BinarySerializer` → `.sav`, menor e não dá pra editar na mão

O jogo não salva o objeto inteiro, ele passa pelo `SaveMapper`, que transforma o `Game` em `SaveData` ( só ids e números ). Na hora de carregar, o `Loader` busca o resto ( raça, classe, item ) pelos ids em `assets/data/`.

As configurações ( resolução, vsync, fps e áudio ) ficam no `settings.cfg`, do lado do jogo.

---

# Wiki do Jogo

Todos os dados ficam em JSON dentro de `assets/data/`, então dá pra mexer sem recompilar.

### Raças e Classes

| Raça    | Descrição                    |
|---------|------------------------------|
| Humano  | Gente do pampa.              |
| Monstro | Criatura das lendas do pampa |

| Classe  | Descrição              |
|---------|------------------------|
| Peão    | Trabalhador do campo.  |
| Monstro | Criatura do mato.      |

> Inimigo é só um `NPC` com tipo `ENEMY` ou `BOSS`, usando a raça e a classe "Monstro" ( reduz tamanho/complexidade ).

### NPCs

| NPC            | Tipo     | Nível |
|----------------|----------|-------|
| Slime          | ENEMY    | 1     |
| Lobisomem      | BOSS     | 4     |
| Boitatá        | BOSS     | 6     |
| Lobisomem Alfa | BOSS     | 9     |
| Mascate        | MERCHANT | 1     |
| Bolicheiro     | MERCHANT | 1     |
| Feirante       | MERCHANT | 1     |
| Vó Chica       | FRIENDLY | 1     |
| Irmão Bento    | FRIENDLY | 1     |
| Tropeiro       | FRIENDLY | 1     |

### Itens

| Item                | Slot       | Raridade | Preço | Descrição                           |
|---------------------|------------|----------|-------|-------------------------------------|
| Chapéu de Aba Larga | HELMET     | COMMON   | 10    | Protege do sol do pampa.            |
| Poncho de Lã        | CHESTPLATE | UNCOMMON | 25    | Quente e resistente.                |
| Bombacha Bordada    | LEGGINGS   | EPIC     | 80    | Bordada pela Vó Chica.              |
| Botas de Garrão     | BOOTS      | COMMON   | 10    | Couro cru, firmes no barro.         |
| Facão de Campo      | RIGHT_HAND | RARE     | 40    | Golpe simples, 1 alvo.              |
| Lança de Lanceiro   | RIGHT_HAND | EPIC     | 120   | Herança dos lanceiros farroupilhas. |
| Rodela de Couro     | LEFT_HAND  | UNCOMMON | 25    | Escudo leve de couro.               |
| Boleadeira          | ACCESSORY  | RARE     | 60    | Três pedras de couro trançado.      |
| Cuia de Mate        | BAG        | COMMON   | 5     | Chimarrão quente: recupera PV.      |
| Erva-mate           | BAG        | COMMON   | 8     | Para um chimarrão: recupera PM.     |
| Chave de Ferro      | BAG        | UNCOMMON | 30    | Abre portas de ferro trancadas.     |

### Status

Todo personagem tem uma `StatusTable` com 8 atributos:

| Sigla | Atributo         |
|-------|------------------|
| `hp`  | vida             |
| `mp`  | mana             |
| `atk` | ataque           |
| `def` | defesa           |
| `spa` | ataque especial  |
| `spd` | defesa especial  |
| `spe` | velocidade       |
| `lck` | sorte            |

O status final é o status base multiplicado pelo `Multiplier` da raça e da classe. Tem dois: `base_status` ( fixo ) e `status` ( o dinâmico, onde perde hp, mp e tals ).

### Drop de Itens

Quando um inimigo morre ele rola a `LootTable` dele. A chance é a `drop_chance` da tabela mais um bônus pela sorte ( `lck` ) de quem matou:

```
chance = min(1.0, drop_chance + lck * 0.001)
```

Se passar, sai um item aleatório da tabela, senão não sai nada ( por isso o retorno é `std::optional<Item>` ).

---

# Diagramas UML

O diagrama de classes tá em mermaid no [`UML/diagramaT1.mmd`](UML/diagramaT1.mmd), e o [`UML/view_diagram.md`](UML/view_diagram.md) é o mesmo diagrama pra ver direto no GitHub. Tem também a versão antiga no draw.io ( `UML/diagramaT1.drawio` ) e os requisitos em [`UML/requirements.md`](UML/requirements.md).

O código é separado em pacotes, um por pasta em `include/` e `src/`:

| Pacote       | O que tem                                                          |
|--------------|--------------------------------------------------------------------|
| `character/` | `Character`, `Player`, `NPC`, raça, classe, status, skills e moves |
| `item/`      | `Item`, `ItemStack`, `Bag` e `LootTable`                           |
| `map/`       | `GameMap` → `Layout` → `Area` → `Room` → `Tile`, e os tipos de sala |
| `game/`      | `Game`, `Battle`, `Dialogue`, `Progress`, `Loader` e `Settings`    |
| `save/`      | `SaveManager`, `SaveMapper`, os serializers e as classes `*Save`   |
| `screen/`    | pilha de telas ( título, exploração, batalha, mochila, config )    |
| `render/`    | `Renderer`, `UIKit`, HUD e caixa de texto ( SDL3 )                 |
| `input/`     | leitura de teclado/mouse e movimento do player                     |
| `exception/` | `RpgException` e as filhas                                         |

---

# Exemplos de Código

### Herança e polimorfismo nos moves

`Move` é abstrata, `Attack` e `Defend` implementam o `execute`. Assim a `Battle` só chama `move.execute(user, target)` sem saber qual é.

```cpp
class Move {
public:
  virtual ~Move();
  virtual void execute(Character& user, Character& target) const = 0;
};

class Attack : public Move {
private:
  unsigned int dmg;
public:
  void execute(Character& user, Character& target) const override;
};
```

### Tipos de sala

Mesma ideia nas salas, cada `Room` tem um `RoomType` e quem decide o que acontece ao entrar é a subclasse:

```
RoomType
├── SafeRoom
│   ├── CheckPointRoom   ( salva e cura )
│   └── ShopRoom         ( compra e venda )
└── UnsafeRoom
    ├── NormalRoom       ( encontro com inimigo )
    ├── HiddenRoom       ( sala escondida )
    └── BossRoom         ( chefe )
```

```cpp
class RoomType {
protected:
  std::string name;
public:
  virtual ~RoomType() = default;
  virtual void onEnter(Game& game) = 0;
  virtual void onInteract(Game&) {} // padrão: nada pra interagir
};
```

### Serializer

O `SaveManager` não sabe se tá salvando em JSON ou binário, ele só conhece a interface:

```cpp
class Serializer {
public:
  virtual ~Serializer() = default;
  virtual void serialize(const SaveData& data, const std::string& path) const = 0;
  virtual SaveData deserialize(const std::string& path) const = 0;
  virtual std::string extension() const = 0; // ".json" ou ".sav"
};

// main.cpp
save_manager("saves", std::make_shared<JsonSerializer>())
```

### Telas

As telas são uma pilha ( `ScreenManager` ). A de cima recebe o input, e se ela for overlay ( mochila, config ) a de baixo continua sendo desenhada por trás.

| Título | Batalha | Mochila | Configurações |
|--------|---------|---------|---------------|
| ![](docs/showcase/screen_title.png) | ![](docs/showcase/screen_battle.png) | ![](docs/showcase/screen_bag.png) | ![](docs/showcase/screen_settings.png) |

---

# Sobre

Trabalho 1 de Programação Orientada a Objetos I, feito em C++17 com SDL3 pra parte gráfica e cereal pro save.

A ideia é um JRPG top-down com cara de 8 bits, inspirado nos JRPGs antigos, mas com o tema do Rio Grande do Sul: gaúcho, pampa, chimarrão e as lendas ( Lobisomem, Boitatá ).

Feito por [jf-fassina](https://github.com/jf-fassina).
