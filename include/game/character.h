#ifndef _CHARACTER_H
#define _CHARACTER_H

class Character {
private:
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
  ~Character();
}

#endif
