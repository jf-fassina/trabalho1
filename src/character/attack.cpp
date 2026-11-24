// REFAC: damage formula, unsigned subtraction
#include <algorithm>
#include <character/attack.h>
#include <character/character.h>

Attack::Attack() : Move(), dmg(0) {}
Attack::Attack(const std::string& nm, unsigned int dmg, unsigned int mp)
    : Move(nm, mp), dmg(dmg) {}

void Attack::execute(Character& user, Character& target) const {
  if (!user.spendMP(this->getMpCost()))
    return;

  // HACK: needs to change in the future
  target.takeDmg(
      std::max(0, static_cast<int>(this->dmg + user.getStatus().getAtk() -
                                   target.getStatus().getDef())));
}

unsigned int Attack::getDmg() const { return this->dmg; }
void Attack::setDmg(unsigned int dmg) { this->dmg = dmg; }
