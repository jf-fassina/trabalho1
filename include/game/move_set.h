#ifndef _MOVE_SET_H
#define _MOVE_SET_H

class MoveSet {
private:
  std::vector<Attack> attacks;
  std::vector<Defend> defenses;

public:
  void addAtk(Attack atk);
  void addDef(Defend def);
};
#endif
