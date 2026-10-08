#ifndef _PLAYER_H
#define _PLAYER_H

class Player {
private:
  Bag bag;
  SkillSet skills;
  unsigned int lvl;
  unsigned int xp;
  Position pos;

public:
  void gainXP(unsigned int amount);
  void lvlUp();
  bool equip(Item item);
};

#endif
