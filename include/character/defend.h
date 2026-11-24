// DONE:
#ifndef _MOVE_DEFEND_H
#define _MOVE_DEFEND_H

#include <character/moves.h>
#include <reused.h>

class Defend : public Move {
private:
  unsigned int deduction, duration;

public:
  Defend();
  Defend(unsigned int deduction, unsigned int duration, unsigned int mp_cost,
         const std::string& name);
  void execute(Character& user, Character& target) const override;
  unsigned int getDeduction() const;
  void setDeduction(unsigned int deduction);
  unsigned int getDuration() const;
  void setDuration(unsigned int duration);
};
#endif
