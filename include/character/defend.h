#ifndef _MOVE_DEFEND_H
#define _MOVE_DEFEND_H

#include <reused.h>

// Character is abstract: only used by reference. defend.cpp includes it.
class Character;

class Defend {
private:
  unsigned int id_def, deduction, duration, mp_cost;
  std::string name;

public:
  void execute(Character& user);
};
#endif
