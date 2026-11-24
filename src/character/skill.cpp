// DONE:
#include <character/character.h>
#include <character/skill.h>

unsigned int Skill::getCurrentID() { return current_id++; }

Skill::Skill()
    : id_skill(getCurrentID()), name(""), desc(""), status(StatusTable()) {}

Skill::Skill(const std::string& name, const std::string& desc,
             const StatusTable& status)
    : id_skill(getCurrentID()), name(name), desc(desc), status(status) {}

void Skill::apply(Character& target) {
  StatusTable s = target.getStatus();
  s.setHP(s.getHP() + status.getHP());
  s.setMP(s.getMP() + status.getMP());
  s.setAtk(s.getAtk() + status.getAtk());
  s.setDef(s.getDef() + status.getDef());
  s.setSpA(s.getSpA() + status.getSpA());
  s.setSpD(s.getSpD() + status.getSpD());
  s.setSpe(s.getSpe() + status.getSpe());
  s.setLck(s.getLck() + status.getLck());
  target.setStatus(s);
}

unsigned int Skill::getId() const { return this->id_skill; }
const std::string& Skill::getName() const { return this->name; }
void Skill::setName(const std::string& name) { this->name = name; }
const std::string& Skill::getDesc() const { return this->desc; }
void Skill::setDesc(const std::string& desc) { this->desc = desc; }
const StatusTable& Skill::getStatus() const { return this->status; }
void Skill::setStatus(const StatusTable& status) { this->status = status; }
