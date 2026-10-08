#ifndef _SKILL_H
#define _SKILL_H

class Skill {
private:
  unsigned int id_skill;
  std::string name;
  std::string desc;
  StatusTable status;

public:
  void apply(Character character);
};
#endif
