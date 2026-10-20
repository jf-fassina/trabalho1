#include <character/character.h>
#include <character/defend.h>

unsigned int Defend::getCurrentID() { return current_id++; }
unsigned int Defend::getID() const { return this->id_def; }

Defend::Defend()
    : deduction(0), duration(0), mp_cost(0), id_def(getCurrentID()), name("") {}
Defend::Defend(unsigned int ded, unsigned int dur, unsigned int mp,
               const std::string& nm)
    : deduction(ded), duration(dur), mp_cost(mp), id_def(getCurrentID()),
      name(nm) {}

unsigned int Defend::getDeduction() const { return this->deduction; }
void Defend::setDeduction(unsigned int deduction) {
  this->deduction = deduction;
}
unsigned int Defend::getDuration() const { return this->duration; }
void Defend::setDuration(unsigned int duration) { this->duration = duration; }
unsigned int Defend::getMpCost() const { return this->mp_cost; }
void Defend::setMpCost(unsigned int mp_cost) { this->mp_cost = mp_cost; }
const std::string& Defend::getName() const { return this->name; }
void Defend::setName(const std::string& name) { this->name = name; }
