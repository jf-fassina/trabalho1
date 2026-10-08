#ifndef _SKILL_SET_H
#define _SKILL_SET_H

class SkillSet {
private:
  std::vector<Skill> list;

public:
  void add(Skill skill);
  std::vector<Skill> getSkills();
};
#endif
