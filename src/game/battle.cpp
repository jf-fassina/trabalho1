#include "character/status_table.h"
#include <game/battle.h>

void Battle::start() {
  // TODO: build turn_order from player + enemies (sorted by speed, FR-13)
}

void Battle::nextTurn() {
  // TODO: advance current_turn, wrap around turn_order, skip incapacitated
  // apply attacks and such
}

void Battle::executeAtk(const Attack& atk, Character& user, Character& target) {
  // TODO: delegate to atk.execute(user, target)
  if (!user.spendMP(atk.getMpCost()))
    return;

  target.takeDmg(atk.getDmg());
  if (target.getStatus().getHP() == 0) {
    // matou o alvo;
  }
}

void Battle::executeDef(const Defend& def, Character& user) {
  // TODO: delegate to def.execute(user)
}

bool Battle::isOver() const {
  for (NPC e : this->enemies)
    if (e.getStatus().getHP() == 0)
      return true;

  return player.getStatus().getHP() == 0;
}

void Battle::calculateRewards() {
  // TODO: sum NPC xpReward -> player.gainXP, roll each enemy's LootTable
  int sum = 0;
  for (NPC e : this->enemies) {
    sum += e.getXpReward();
    e.getLootTable().drop(player.getStatus());
  }

  player.gainXP(sum);
}

const Player& Battle::getPlayer() const { return this->player; }
void Battle::setPlayer(const Player& player) { this->player = player; }
const std::vector<NPC>& Battle::getEnemies() const { return this->enemies; }
void Battle::setEnemies(const std::vector<NPC>& enemies) {
  this->enemies = enemies;
}
const std::vector<Character*>& Battle::getTurnOrder() const {
  return this->turn_order;
}
unsigned int Battle::getCurrentTurn() const { return this->current_turn; }
