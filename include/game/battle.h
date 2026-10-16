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
  std::vector<Character*> turn_order; // non-owning: points into player/enemies
  unsigned int current_turn;

public:
  void start();
  void nextTurn();
  void executeAtk(Attack atk, Character& user, Character& target);
  void executeDef(Defend def, Character& user);
  bool isOver();
  void calculateRewards();
};
#endif
