#include "character/status_table.h"
#include <game/battle.h>

void Battle::start() {
  // TODO: build turn_order from player + enemies (sorted by speed, FR-13)
  // turn_order.clear(); push &player, then &e for each e in enemies;
  // std::stable_sort by getStatus().getSpe(), highest first (player first
  // on ties); current_turn = 0.
  // The pointers point into this->enemies: never resize it after start().
}

void Battle::nextTurn() {
  // TODO: advance current_turn, wrap around turn_order, skip incapacitated
  // apply attacks and such
  // current_turn = (current_turn + 1) % turn_order.size(); repeat while
  // that character has 0 HP (at most turn_order.size() times). Count
  // down active defenses (Defend duration) here. The enemy's action is
  // picked by Game::update, not here.
}

void Battle::executeAtk(const Attack& atk, Character& user, Character& target) {
  // TODO: delegate to atk.execute(user, target)
  // Attack has no execute() yet: add Attack::execute(Character& user,
  // Character& target) holding this body and call it here.
  // Damage should use stats, e.g. max(1, dmg + user atk - target def).
  // When the target reaches 0 HP ("matou o alvo"): if it is an NPC,
  // setAlive(false).
  if (!user.spendMP(atk.getMpCost()))
    return;

  target.takeDmg(atk.getDmg());
  if (target.getStatus().getHP() == 0) {
    // matou o alvo;
  }
}

void Battle::executeDef(const Defend& def, Character& user) {
  // TODO: delegate to def.execute(user)
  // Add Defend::execute(Character& user) and call it here:
  // 1. if (!user.spendMP(def.getMpCost())) return;
  // 2. give user an active defense (deduction, turns left = duration):
  //    Character needs a field for it; takeDmg subtracts the deduction
  //    while it lasts, nextTurn counts it down.
}

bool Battle::isOver() const {
  if (player.getStatus().getHP() == 0)
    return false;

  for (NPC e : this->enemies)
    if (e.getStatus().getHP() > 0)
      return false;

  return true;
}

void Battle::calculateRewards() {
  // TODO: sum NPC xpReward -> player.gainXP, roll each enemy's LootTable
  // XP is done below. Still missing:
  // 1. drop() result is thrown away: if (auto item = ...drop(...)) add it
  //    to the bag (Bag b = player.getBag(); b.add(*item, 1);
  //    player.setBag(b)).
  // 2. only count enemies with 0 HP (not after a flee).
  // 3. loop with const NPC& e (no copies).
  int sum = 0;
  for (NPC& e : this->enemies) {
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
