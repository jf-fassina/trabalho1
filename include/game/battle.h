// WIP: enemy moves, rewards
#ifndef _BATTLE_H
#define _BATTLE_H

#include <character/character.h>
#include <character/moves.h>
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
  std::pair<Move*, Character*> mv_tgt{nullptr, nullptr};
  unsigned int current_turn = 0;

public:
  Battle() = default;
  void start();
  void nextTurn();
  void executeMove(Move& move, Character& user, Character& target);
  bool isOver() const;
  void calculateRewards();
  const Player& getPlayer() const;
  void setPlayer(const Player& player);
  const std::vector<NPC>& getEnemies() const;
  void setEnemies(const std::vector<NPC>& enemies);
  const std::vector<Character*>& getTurnOrder() const;
  unsigned int getCurrentTurn() const;
};
#endif
