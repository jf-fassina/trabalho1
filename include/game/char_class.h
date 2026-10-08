#ifndef _CHARACTER_CLASS_H
#define _CHARACTER_CLASS_H

class CharClass {
private:
  unsigned int id_class;
  std::string name;
  std::string desc;
  Multiplier mult;
  SkillSet skills;

public:
  StatusTable applyMult(StatusTable status_table);
};
#endif
