#ifndef _BATTLE_H
#define _BATTLE_H

#include <character/attack.h>
#include <character/character.h>
#include <character/defend.h>
#include <character/npc.h>
#include <character/player.h>
#include <reused.h>

// Battle menu commands, in the order of the 2x3 command grid.
enum BattleCommand {
  CMD_ATTACK,
  CMD_ITEM,
  CMD_SKILL,
  CMD_FLEE,
  CMD_DEFEND,
  CMD_PAUSE,
  CMD_COUNT
};

class Battle {
private:
  Player player;
  std::vector<NPC> enemies;
  std::vector<Character*> turn_order;
  unsigned int current_turn = 0;

public:
  void start();
  void nextTurn();
  void executeAtk(const Attack& atk, Character& user, Character& target);
  void executeDef(const Defend& def, Character& user);
  bool isOver() const;
  void calculateRewards();
  const Player &getPlayer() const;
  void setPlayer(const Player &player);
  const std::vector<NPC> &getEnemies() const;
  void setEnemies(const std::vector<NPC> &enemies);
  const std::vector<Character*> &getTurnOrder() const;
  unsigned int getCurrentTurn() const;
};
#endif
