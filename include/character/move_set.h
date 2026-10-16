#ifndef _MOVE_SET_H
#define _MOVE_SET_H

#include <character/attack.h>
#include <character/defend.h>
#include <reused.h>

class MoveSet {
private:
  std::vector<Attack> attacks;
  std::vector<Defend> defenses;

public:
  void addAtk(Attack atk);
  void addDef(Defend def);
};
#endif
