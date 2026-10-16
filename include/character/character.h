#ifndef _CHARACTER_H
#define _CHARACTER_H

#include <character/char_class.h>
#include <character/move_set.h>
#include <character/race.h>
#include <character/status_table.h>
#include <reused.h>

// Abstract: pure virtual destructor (defined in character.cpp).
class Character {
protected:
  std::string name;
  bool sex;
  Race race;
  CharClass char_class;
  StatusTable base_status;
  StatusTable status;
  MoveSet moves;

public:
  void calculateStatus();
  void takeDmg(unsigned int amount);
  void heal(unsigned int amount);
  Character();
  virtual ~Character() = 0;
};

#endif
