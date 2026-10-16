#ifndef _MOVE_DEFEND_H
#define _MOVE_DEFEND_H

#include <reused.h>

// Character is abstract: only used by reference. defend.cpp includes it.
class Character;

class Defend {
private:
  unsigned int id_def;
  std::string name;
  unsigned int deduction;
  unsigned int duration;
  unsigned int mp_cost;

public:
  void execute(Character& user);
};
#endif
