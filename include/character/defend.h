#ifndef _MOVE_DEFEND_H
#define _MOVE_DEFEND_H

#include <reused.h>

// Character is abstract: only used by reference. defend.cpp includes it.
class Character;

class Defend {
private:
  static inline unsigned int current_id = 0;
  unsigned int deduction, duration, mp_cost;
  unsigned int id_def;
  std::string name;

public:
  Defend();
  Defend(unsigned int deduction, unsigned int duration, unsigned int mp_cost,
         const std::string& name);
  static unsigned int getCurrentID();
  unsigned int getID() const;
  unsigned int getDeduction() const;
  void setDeduction(unsigned int deduction);
  unsigned int getDuration() const;
  void setDuration(unsigned int duration);
  unsigned int getMpCost() const;
  void setMpCost(unsigned int mp_cost);
  const std::string &getName() const;
  void setName(const std::string &name);
};
#endif
