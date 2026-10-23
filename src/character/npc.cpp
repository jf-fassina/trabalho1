#include <character/npc.h>
#include <game/game.h>

void NPC::interact(Game& game) {
  // vai depender no type
  switch (type) {
  case FRIENDLY:
    // TODO: talk or give quest
    game.openDialogue(*this);
    break;
  case MERCHANT:
    // TODO: open shop
    game.openDialogue(*this);
    break;
  case ENEMY:
    // TODO: start Battle
    break;
  case BOSS:
    // TODO: start Boss battle
    break;
  default:
    // TODO: do nothing?
    // throw rpg_exception retardedNPC !!!!
    break;
  }
}

unsigned int NPC::getIdNpc() const { return this->id_npc; }
unsigned int NPC::getXpReward() const { return this->xp_reward; }
unsigned int NPC::getLvl() const { return this->lvl; }
NPCType NPC::getType() const { return this->type; }
bool NPC::isInteractable() const { return this->interactable; }
bool NPC::isAlive() const { return this->alive; }
const LootTable& NPC::getLootTable() const { return this->loot_table; }
const Position& NPC::getPosition() const { return this->position; }
void NPC::setIdNpc(unsigned int id_npc) { this->id_npc = id_npc; }
void NPC::setXpReward(unsigned int xp_reward) { this->xp_reward = xp_reward; }
void NPC::setLvl(unsigned int lvl) { this->lvl = lvl; }
void NPC::setType(NPCType type) { this->type = type; }
void NPC::setInteractable(bool interactable) {
  this->interactable = interactable;
}
void NPC::setAlive(bool alive) { this->alive = alive; }
void NPC::setLootTable(const LootTable& loot_table) {
  this->loot_table = loot_table;
}
void NPC::setPosition(const Position& position) { this->position = position; }
const std::vector<std::string>& NPC::getDialogue() const {
  return this->dialogue;
}
void NPC::setDialogue(const std::vector<std::string>& dialogue) {
  this->dialogue = dialogue;
}
