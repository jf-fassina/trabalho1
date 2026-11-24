// DONE:
#include <character/skill_set.h>

void SkillSet::add(const Skill& skill) { this->list.push_back(skill); }
void SkillSet::rm(const Skill& skill) {
  list.erase(std::remove_if(
                 list.begin(), list.end(),
                 [&](const Skill& sk) { return sk.getId() == skill.getId(); }),
             list.end());
}
const std::vector<Skill>& SkillSet::getList() const { return this->list; }
void SkillSet::setList(const std::vector<Skill>& list) { this->list = list; }
