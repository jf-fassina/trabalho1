// DONE:
#ifndef _MOVE_ATTACK_H
#define _MOVE_ATTACK_H

#include <character/moves.h>
#include <reused.h>

class Attack : public Move {
private:
  unsigned int dmg;

public:
  Attack();
  Attack(const std::string& name, unsigned int dmg, unsigned int mp_cost);
  void execute(Character& user, Character& target) const override;
  unsigned int getDmg() const;
  void setDmg(unsigned int dmg);
};
#endif
