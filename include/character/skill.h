#ifndef _SKILL_H
#define _SKILL_H

#include <character/status_table.h>
#include <reused.h>

// Cycle: character.h -> char_class.h/race.h -> skill_set.h -> skill.h.
// Only forward declare Character here; skill.cpp includes the full header.
class Character;

class Skill {
private:
  unsigned int id_skill;
  std::string name, desc;
  StatusTable status;

public:
  void apply(Character& character);
};
#endif
