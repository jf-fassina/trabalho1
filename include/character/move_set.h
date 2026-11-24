// DONE:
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
  void addAtk(const Attack& atk);
  void addDef(const Defend& def);
  void rmAtk(const Attack& atk);
  void rmDef(const Defend& def);

  const std::vector<Attack>& getAttacks() const;
  void setAttacks(const std::vector<Attack>& attacks);
  const std::vector<Defend>& getDefenses() const;
  void setDefenses(const std::vector<Defend>& defenses);
};
#endif
