// WIP: quest, shop and battle interactions
#include <character/npc.h>
#include <game/game.h>

void NPC::interact(Game& game) {
  // vai depender no type
  switch (type) {
  case FRIENDLY:
    // TODO: talk or give quest
    // Dialogue already opens. Quest: if Progress has no event
    // "quest_<id_npc>_given", set it and show the quest lines; if the
    // quest is done, give the reward and set "quest_<id_npc>_done".
    game.openDialogue(*this);
    break;
  case MERCHANT:
    // TODO: open shop
    // After the dialogue, open a shop screen (new ShopScreen class) with
    // the current ShopRoom's stock; buy/sell go through ShopRoom::buy/sell.
    // Game cannot push screens: set game_state = MENU (or a flag) and let
    // ExploreScreen push it.
    game.openDialogue(*this);
    break;
  case ENEMY:
    // TODO: start Battle
    // game.startBattle({*this});
    break;
  case BOSS:
    // TODO: start Boss battle
    // game.startBattle({*this}); mark it as a boss battle: no flee, and on
    // a win Game::endBattle sets BossRoom defeated + Progress event.
    break;
  default:
    // TODO: do nothing?
    // throw rpg_exception retardedNPC !!!!
    // Every NPCType is handled above, so this only runs on bad data (an
    // int cast to NPCType). Throw RpgException("unknown NPC type") or
    // leave it empty.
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
