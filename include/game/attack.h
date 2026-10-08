#ifndef _MOVE_ATTACK_H
#define _MOVE_ATTACK_H

class Attack {
private:
  unsigned int id_atk;
  std::string name;
  unsigned int dmg;
  unsigned int mp_cost;

public:
  void execute(Character user, Character target);
};
#endif
