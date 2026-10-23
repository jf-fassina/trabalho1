#include <game/game.h>

void Game::update(float dt) {
  // TODO: update according to game_state (EXPLORING / BATTLE / MENU / DIALOGUE)
}

void Game::movePlayer(int dx, int dy) {
  // TODO: check collision (Tile::isWalkable, NPCs) before moving
  Position pos = player.getPos();
  pos.setX(pos.getX() + dx);
  pos.setY(pos.getY() + dy);
  player.setPos(pos);
}

void Game::attack(int tx, int ty) {
  // TODO: attack whatever is on tile (tx, ty)
}

void Game::interact(int tx, int ty) {
  // TODO: interact with whatever is on tile (tx, ty)
  // checkpoint tile: current room's getType()->onInteract(*this)
  if (game_state != EXPLORING)
    return;
  std::vector<NPC> npcs = current_map.getNPCs();
  for (NPC& npc : npcs) {
    const Position& p = npc.getPosition();
    if (!npc.isAlive() || std::lround(p.getX()) != tx ||
        std::lround(p.getY()) != ty)
      continue;
    // TODO: only reach NPCs next to the player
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
}

void Game::useItem(unsigned int index) {
  // TODO: equip/unequip gear or use a consumable (Item::use) from the bag
}

const Dialogue& Game::getDialogue() const { return this->dialogue; }

void Game::changeMap(unsigned int id_map) {
  // TODO: load the map through Loader and replace current_map
}

void Game::startBattle(const std::vector<NPC>& enemies) {
  // TODO: create the Battle, set game_state = BATTLE
  this->game_state = GameState::BATTLE;
  battle.setPlayer(player);
  battle.setEnemies(enemies);

  battle.start();
}

void Game::endBattle() {
  // TODO: battle.calculateRewards(), set game_state = EXPLORING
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
