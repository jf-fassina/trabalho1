#ifndef _MOVE_ATTACK_H
#define _MOVE_ATTACK_H

#include <reused.h>

// Character is abstract: only used by reference. attack.cpp includes it.
class Character;

class Attack {
private:
  static inline unsigned int current_id = 0;
  unsigned int dmg, mp_cost;
  unsigned int id_atk;
  std::string name;

public:
  Attack();
  Attack(const std::string& name, unsigned int dmg, unsigned int mp_cost);
  static unsigned int getCurrentID();
  unsigned int getID() const;
  unsigned int getDmg() const;
  void setDmg(unsigned int dmg);
  unsigned int getMpCost() const;
  void setMpCost(unsigned int mp_cost);
  const std::string& getName() const;
  void setName(const std::string& name);
};
#endif
