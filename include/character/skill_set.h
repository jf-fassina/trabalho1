// DONE:
#ifndef _SKILL_SET_H
#define _SKILL_SET_H

#include <character/skill.h>
#include <reused.h>

class SkillSet {
private:
  std::vector<Skill> list;

public:
  void add(const Skill& skill);
  void rm(const Skill& skill);
  const std::vector<Skill> &getList() const;
  void setList(const std::vector<Skill> &list);
};
#endif
