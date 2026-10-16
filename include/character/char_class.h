#ifndef _CHARACTER_CLASS_H
#define _CHARACTER_CLASS_H

#include <character/multiplier.h>
#include <character/skill_set.h>
#include <character/status_table.h>
#include <reused.h>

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
