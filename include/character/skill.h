// DONE:
#ifndef _SKILL_H
#define _SKILL_H

#include <character/status_table.h>
#include <reused.h>

// Cycle: character.h -> char_class.h/race.h -> skill_set.h -> skill.h.
// Only forward declare Character here; skill.cpp includes the full header.
class Character;

class Skill {
private:
  static inline unsigned int current_id = 0;
  unsigned int id_skill;
  std::string name, desc;
  StatusTable status;

public:
  Skill();
  Skill(const std::string& name, const std::string& desc, const StatusTable& status);
  static unsigned int getCurrentID();
  void apply(Character& character);
  unsigned int getId() const;
  const std::string& getName() const;
  void setName(const std::string& name);
  const std::string& getDesc() const;
  void setDesc(const std::string& desc);
  const StatusTable& getStatus() const;
  void setStatus(const StatusTable& status);
};
#endif
