// DONE:
#include <character/char_class.h>
#include <character/multiplier.h>

StatusTable CharClass::applyMult(StatusTable status_table) const {
  status_table.applyMult(mult);
  return status_table;
}

unsigned int CharClass::getCurrentId() { return current_id++; }

CharClass::CharClass()
    : id_class(getCurrentId()), name(""), desc(""), mult(Multiplier()),
      skills(SkillSet()) {}

CharClass::CharClass(const std::string& name, const std::string& desc,
                     const Multiplier& mult, const SkillSet& skills)
    : id_class(getCurrentId()), name(name), desc(desc), mult(mult),
      skills(skills) {}

unsigned int CharClass::getId() const { return this->id_class; }
void CharClass::setId(unsigned int id_class) { this->id_class = id_class; }
const std::string& CharClass::getName() const { return this->name; }
void CharClass::setName(const std::string& name) { this->name = name; }
const std::string& CharClass::getDesc() const { return this->desc; }
void CharClass::setDesc(const std::string& desc) { this->desc = desc; }
const Multiplier& CharClass::getMult() const { return this->mult; }
void CharClass::setMult(const Multiplier& mult) { this->mult = mult; }
const SkillSet& CharClass::getSkills() const { return this->skills; }
void CharClass::setSkills(const SkillSet& skills) { this->skills = skills; }
