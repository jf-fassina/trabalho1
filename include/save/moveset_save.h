// DONE:
#ifndef _MOVE_SET_SAVE_H
#define _MOVE_SET_SAVE_H

#include <reused.h>

class AttackSave {
public:
  std::string name;
  unsigned int dmg, mp_cost;
};

class DefendSave {
public:
  std::string name;
  unsigned int deduction, duration, mp_cost;
};

class MoveSetSave {
public:
  std::vector<AttackSave> attacks;
  std::vector<DefendSave> defenses;
};
#endif
