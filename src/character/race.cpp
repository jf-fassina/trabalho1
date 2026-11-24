// DONE:
#include "character/skill_set.h"
#include <character/multiplier.h>
#include <character/race.h>
#include <character/status_table.h>

unsigned int Race::getCurrentID() { return current_id++; }

Race::Race()
    : id_race(getCurrentID()), name(""), desc(""), mult(Multiplier()),
      skills(SkillSet()) {}

Race::Race(const std::string& name, const std::string& desc,
           const Multiplier& mult, const SkillSet& skills)
    : id_race(getCurrentID()), name(name), desc(desc), mult(mult),
      skills(skills) {}

unsigned int Race::getId() const { return this->id_race; }
void Race::setId(unsigned int id_race) { this->id_race = id_race; }
const std::string& Race::getName() const { return this->name; }
void Race::setName(const std::string& name) { this->name = name; }
const std::string& Race::getDesc() const { return this->desc; }
void Race::setDesc(const std::string& desc) { this->desc = desc; }
const Multiplier& Race::getMult() const { return this->mult; }
void Race::setMult(const Multiplier& mult) { this->mult = mult; }
const SkillSet& Race::getSkills() const { return this->skills; }
void Race::setSkills(const SkillSet& skills) { this->skills = skills; }

StatusTable Race::applyMult(const StatusTable& st) const {
  StatusTable result = st;
  result.applyMult(mult);
  return result;
}
