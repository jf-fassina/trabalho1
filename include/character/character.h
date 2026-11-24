// WIP: active defense field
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
  StatusTable base_status; // Status fixo
  StatusTable status;      // Status dinamico ( onde perde hp, mp e tals )
  MoveSet moves;

public:
  void calculateStatus();
  void takeDmg(unsigned int amount);
  void heal(unsigned int amount);
  bool spendMP(unsigned int amount);
  void restoreMP(unsigned int amount);
  Character();
  virtual ~Character() = 0;

  const std::string& getName() const;
  void setName(const std::string& name);
  bool isSex() const;
  void setSex(bool sex);
  const Race& getRace() const;
  void setRace(const Race& race);
  const CharClass& getCharClass() const;
  void setCharClass(const CharClass& char_class);
  const StatusTable& getBaseStatus() const;
  void setBaseStatus(const StatusTable& base_status);
  const StatusTable& getStatus() const;
  void setStatus(const StatusTable& status);
  const MoveSet& getMoves() const;
  void setMoves(const MoveSet& moves);
};

#endif
