#ifndef _BATTLE_H
#define _BATTLE_H

class Battle {
private:
  Player player;
  std::vector<NPC> enemies;
  std::vector<Character> turn_order;
  uint8_t current turn;

public:
  void start();
  void nextTurn();
  void executeAtk(Attack atk, Character user, Character target);
  void executeDef(Defend def, Character user);
  bool isOver();
  void calculateRewards();
};
