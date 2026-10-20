#ifndef _BATTLE_H
#define _BATTLE_H

#include <character/attack.h>
#include <character/character.h>
#include <character/defend.h>
#include <character/npc.h>
#include <character/player.h>
#include <reused.h>

class Battle {
private:
  Player player;
  std::vector<NPC> enemies;
  std::vector<Character*> turn_order;
  unsigned int current_turn;

public:
  void start();
  void nextTurn();
  void executeAtk(const Attack& atk, Character& user, Character& target);
  void executeDef(const Defend& def, Character& user);
  bool isOver() const;
  void calculateRewards();
  const Player &getPlayer() const;
  const std::vector<NPC> &getEnemies() const;
  const std::vector<Character*> &getTurnOrder() const;
  unsigned int getCurrentTurn() const;
};
#endif
