// WIP: collision, interactions, battle flow, map change
#include <game/game.h>

Game::Game() {}

const Room& Game::getCurrentRoom() const {
  return current_map.getRoom(player.getPos().getIdRoom());
}

// CRITICAL: GAME cpp
void Game::update(float dt) {
  // TODO: update according to game_state (EXPLORING / BATTLE / MENU / DIALOGUE)
  // switch (game_state):
  //   EXPLORING: move NPCs / count down timers (nothing yet).
  //   BATTLE:    if battle.isOver() -> endBattle(); else if the current turn
  //              is an enemy's, pick its attack (simple AI: first attack in
  //              its MoveSet against the player) and battle.nextTurn().
  //   MENU, DIALOGUE: nothing, the world is paused.
}

void Game::movePlayer(int dx, int dy) {
  // TODO: check collision (Tile::isWalkable, NPCs) before moving
  // 2. current room: Game must know it (Position has id_map but no room
  //    id; add one)
  // 3. an alive NPC standing on (nx, ny) -> return.
  // 4. diagonal step: also block when both side cells are solid (no
  //    cutting corners).
  // 5. door object on the cell with to.room >= 0 -> enter that room
  //    (Room::enter) and put the player on the target door's front cell.
  // 6. HAZARD tile -> player.takeDmg(...).
  Position pos = player.getPos();
  float ft_x = pos.getX() + dx, ft_y = pos.getY() + dy;
  if (getCurrentRoom()
          .getTile(static_cast<unsigned int>(ft_x),
                   static_cast<unsigned int>(ft_y))
          .isWalkable()) {
    pos.setX(ft_x);
    pos.setY(ft_y);
    player.setPos(pos);
  }
}

void Game::attack(int tx, int ty) {
  // TODO: attack whatever is on tile (tx, ty)
  // Only while EXPLORING, and only next to the player (|tx - px| <= 1 and
  // |ty - py| <= 1).
  //   alive ENEMY/BOSS NPC on the tile -> startBattle({npc}) (player
  //   struck first: could give the player the first turn).
  //   breakable object (CRATE, BARREL) -> break it, roll its loot.
  //   anything else -> nothing.
}

void Game::interact(int tx, int ty) {
  // TODO: interact with whatever is on tile (tx, ty)
  // checkpoint tile: current room's getType()->onInteract(*this)
  // Order: 1. NPC on the tile (loop below).
  //        2. MapObject covering the tile:
  //           door: open/close; DOOR_IRON needs the KEY item in the bag;
  //           chest: add its loot to the bag, state -> OPEN;
  //           CHECKPOINT_FIRE: current room's onInteract (above);
  //           SECRET_PASSAGE: state HIDDEN -> OPEN.
  if (game_state != EXPLORING)
    return;
  std::vector<NPC> npcs = current_map.getNPCs();
  for (NPC& npc : npcs) {
    const Position& p = npc.getPosition();
    if (!npc.isAlive() || std::lround(p.getX()) != tx ||
        std::lround(p.getY()) != ty)
      continue;
    // TODO: only reach NPCs next to the player
    // Before interacting: px, py = player.getPos(); skip unless
    // max(|tx - px|, |ty - py|) == 1 (8 neighbours; use |dx| + |dy| == 1
    // for 4) and npc.isInteractable().
    npc.interact(*this);
    current_map.setNPCs(npcs); // keep what the interaction changed
    return;
  }
}

void Game::openDialogue(const NPC& npc) {
  if (npc.getDialogue().empty())
    return;
  dialogue = Dialogue(npc.getName(), npc.getType(), npc.getDialogue());
  game_state = DIALOGUE;
}

void Game::advanceDialogue() {
  if (!dialogue.next())
    closeDialogue();
}

void Game::closeDialogue() {
  dialogue = Dialogue();
  game_state = EXPLORING;
}

void Game::battleCommand(BattleCommand command) {
  // TODO: act on the command (attack/defend via Battle, item/skill pickers,
  // flee roll), then battle.nextTurn()
  // switch (command):
  //   CMD_ATTACK: battle.executeMove(player's chosen attack, player, target).
  //   CMD_DEFEND: battle.executeMove(player's chosen defense, player, player).
  //   CMD_ITEM / CMD_SKILL: the screen opens a picker, then calls back.
  //   CMD_FLEE:   roll with Random::rng() (chance from spe/lck); success ->
  //               end the battle without rewards. Never against a BOSS.
  //   CMD_PAUSE:  pause menu, does not use the turn.
  // Then: battle.isOver() ? endBattle() : battle.nextTurn().
  // Battle keeps its own copy of the player: copy it back with
  // setPlayer(battle.getPlayer()) so damage/MP stick.
}

void Game::useItem(unsigned int index) {
  // TODO: equip/unequip gear or use a consumable (Item::use) from the bag
  // 1. Bag bag = player.getBag(); stack = bag.getItems()[index].
  // 2. consumable (equip slot BAG): item.use(player); bag.rm(item, 1).
  // 3. gear, already equipped: stack.setEquipped(false).
  //    gear, not equipped:     player.equip(item).
  // 4. player.calculateStatus() so gear stats count.
  // 5. set bag/player back (getters are const: copy, change, set).
}

const Dialogue& Game::getDialogue() const { return this->dialogue; }

void Game::changeMap(unsigned int id_map) {
  // TODO: load the map through Loader and replace current_map
  // 1. Game has no Loader: pass one in (changeMap(id, loader)) or keep
  //    every map loaded in Game.
  // 2. current_map = loader.loadGameMap(id_map);
  // 3. player position: id_map = id_map, x/y = the start room's entry
  //    (first CHECKPOINT room, or the door the player came through).
}

void Game::startBattle(const std::vector<NPC>& enemies) {
  // TODO: create the Battle, set game_state = BATTLE
  // Done below. Still missing: return early when enemies is empty, and
  // reset the battle (turn counter, old log) before reusing it.
  this->game_state = GameState::BATTLE;
  battle.setPlayer(player);
  battle.setEnemies(enemies);

  battle.start();
}

void Game::endBattle() {
  // TODO: battle.calculateRewards(), set game_state = EXPLORING
  // Done below. Still missing:
  // 1. player = battle.getPlayer(); rewards and damage land on the
  //    battle's copy, not on Game::player.
  // 2. defeated enemies: setAlive(false) on them in current_map.
  // 3. player HP 0: respawn at the last checkpoint (Progress variables)
  //    instead of giving rewards.
  // 4. boss won: BossRoom::setDefeated(true) + Progress event
  //    "boss_<id>".
  battle.calculateRewards();
  this->game_state = GameState::EXPLORING;
}

const Player& Game::getPlayer() const { return this->player; }
void Game::setPlayer(const Player& player) { this->player = player; }
const GameMap& Game::getCurrentMap() const { return this->current_map; }
void Game::setCurrentMap(const GameMap& current_map) {
  this->current_map = current_map;
}
const GameMap& Game::getBaseMap() const { return this->base_map; }
void Game::setBaseMap(const GameMap& base_map) { this->base_map = base_map; }
const Progress& Game::getProgress() const { return this->progress; }
void Game::setProgress(const Progress& progress) { this->progress = progress; }
const Battle& Game::getBattle() const { return this->battle; }
void Game::setBattle(const Battle& battle) { this->battle = battle; }
GameState Game::getState() const { return this->game_state; }
void Game::setState(GameState game_state) { this->game_state = game_state; }
