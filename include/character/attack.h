#ifndef _MOVE_ATTACK_H
#define _MOVE_ATTACK_H

#include <reused.h>

// Character is abstract: only used by reference. attack.cpp includes it.
class Character;

class Attack {
private:
  unsigned int id_atk, dmg, mp_cost;
  std::string name;

public:
  void execute(Character& user, Character& target);
};
#endif
