#ifndef _PLAYER_H
#define _PLAYER_H

#include <character/character.h>
#include <character/position.h>
#include <character/skill_set.h>
#include <item/bag.h>
#include <item/item.h>
#include <reused.h>

class Player : public Character {
private:
  Bag bag;
  SkillSet skills;
  unsigned int lvl, xp;
  Position pos;

public:
  void gainXP(unsigned int amount);
  void lvlUp();
  bool equip(Item item);
  int getRequiredXP();
};

#endif
