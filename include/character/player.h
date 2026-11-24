// DONE:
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
  unsigned int lvl, xp, gold;
  Position pos;

  static float growth(unsigned int lvl); // stat multiplier at lvl, f(lvl)

public:
  Player();
  void gainXP(unsigned int amount);
  void lvlUp();
  bool equip(const Item& item);
  unsigned int getRequiredXP() const;
  const Bag& getBag() const;
  void setBag(const Bag& bag);
  const SkillSet& getSkills() const;
  void setSkills(const SkillSet& skills);
  unsigned int getLvl() const;
  void setLvl(unsigned int lvl);
  unsigned int getXp() const;
  void setXp(unsigned int xp);
  unsigned int getGold() const;
  void setGold(unsigned int gold);
  const Position& getPos() const;
  void setPos(const Position& pos);
};

#endif
