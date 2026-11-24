// WIP: enemy moves, rewards
#include "character/moves.h"
#include "character/status_table.h"
#include <algorithm>
#include <cstdlib>
#include <game/battle.h>

void Battle::start() {
  this->turn_order.clear();
  this->turn_order.push_back(&player);
  for (auto& e : this->enemies)
    this->turn_order.push_back(&e);

  std::stable_sort(this->turn_order.begin(), this->turn_order.end(),
                   [](Character* a, Character* b) {
                     return a->getStatus().getSpe() > b->getStatus().getSpe();
                   });
  this->current_turn = 0;
}

void Battle::nextTurn() {
  // INFO: vou considerar neste momento que somente 1 inimigo aparecerá por vez
  for (this->current_turn = 0; this->current_turn < this->turn_order.size();
       this->current_turn++) {
    Character* c = this->turn_order[this->current_turn];
    if (c->getStatus().getHP() == 0)
      continue;
    // MAJOR: Make enemies pick random move to do when it is its turn
    //    Move& rndm_move = [&](NPC& n) -> Move& { return n.getMoves(random());
    //    };

    //    NPC npc = dynamic_cast<NPC>(c)
    //                  ? executeMove(rndm_move, npc, this->player)
    //                  : executeMove(this->mv_tgt.first, *c, mv_tgt.second);

    // executa a ação de c
  }
  this->current_turn = 0;
  /* check order
   * do the attack
   * if npc → random attack here
   * if player → get attack he chose
   * see if they dead bfr atk
   */

  // down active defenses (Defend duration) here. The enemy's action is
  // picked by Game::update, not here.
}

void Battle::executeMove(Move& move, Character& user, Character& target) {
  // Polymorphic: Attack deals damage, Defend guards the user (target unused).
  // TODO: when the target reaches 0 HP ("matou o alvo"): if it is an NPC,
  // setAlive(false).
  move.execute(user, target);
  if (target.getStatus().getHP() == 0) {
    if (NPC* npc = dynamic_cast<NPC*>(&target))
      npc->setAlive(false);
    else {
      // TODO: executeMove else
    }
  }
}

bool Battle::isOver() const {
  if (player.getStatus().getHP() == 0)
    return true;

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
