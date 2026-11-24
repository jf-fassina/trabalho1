// DONE:
#ifndef _RACE_H
#define _RACE_H

#include <character/multiplier.h>
#include <character/skill_set.h>
#include <character/status_table.h>
#include <reused.h>

class Race {
private:
  static inline unsigned int current_id = 0;
  unsigned int id_race;
  std::string name, desc;
  Multiplier mult;
  SkillSet skills;

public:
  Race();
  Race(const std::string& name, const std::string& desc, const Multiplier& mult, const SkillSet& skills);
  StatusTable applyMult(const StatusTable& status_table) const;
  static unsigned int getCurrentID();
  unsigned int getId() const;
  void setId(unsigned int id_race);
  const std::string& getName() const;
  void setName(const std::string& name);
  const std::string& getDesc() const;
  void setDesc(const std::string& desc);
  const Multiplier& getMult() const;
  void setMult(const Multiplier& mult);
  const SkillSet& getSkills() const;
  void setSkills(const SkillSet& skills);
};
#endif
