// DONE:
#ifndef _CHARACTER_CLASS_H
#define _CHARACTER_CLASS_H

#include "character/skill.h"
#include <character/multiplier.h>
#include <character/skill_set.h>
#include <character/status_table.h>
#include <reused.h>

class CharClass {
private:
  static inline unsigned int current_id = 0;
  unsigned int id_class;
  std::string name, desc;
  Multiplier mult;
  SkillSet skills;

public:
  StatusTable applyMult(StatusTable status_table) const;
  static unsigned int getCurrentId();
  CharClass();
  CharClass(const std::string& name, const std::string& desc, const Multiplier& mult, const SkillSet& skills);

  unsigned int getId() const;
  void setId(unsigned int id_class);
  const std::string &getName() const;
  void setName(const std::string &name);
  const std::string &getDesc() const;
  void setDesc(const std::string &desc);
  const Multiplier &getMult() const;
  void setMult(const Multiplier &mult);
  const SkillSet &getSkills() const;
  void setSkills(const SkillSet &skills);
};
#endif
