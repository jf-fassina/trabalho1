// WIP: active defense
#include <character/character.h>
#include <character/defend.h>

Defend::Defend() : Move(), deduction(0), duration(0) {}
Defend::Defend(unsigned int ded, unsigned int dur, unsigned int mp,
               const std::string& nm)
    : Move(nm, mp), deduction(ded), duration(dur) {}

void Defend::execute(Character& user, Character&) const {
  // TODO: give user an active defense (deduction, turns left = duration):
  //    Character needs a field for it; takeDmg subtracts the deduction
  //    while it lasts, Battle::nextTurn counts it down.
  if (!user.spendMP(this->getMpCost()))
    return;
}

unsigned int Defend::getDeduction() const { return this->deduction; }
void Defend::setDeduction(unsigned int deduction) {
  this->deduction = deduction;
}
unsigned int Defend::getDuration() const { return this->duration; }
void Defend::setDuration(unsigned int duration) { this->duration = duration; }
