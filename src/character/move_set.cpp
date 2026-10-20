#include "character/defend.h"
#include <algorithm>
#include <character/move_set.h>

void MoveSet::addAtk(const Attack& atk) { attacks.push_back(atk); }

void MoveSet::addDef(const Defend& def) { defenses.push_back(def); }

void MoveSet::rmAtk(const Attack& atk) {
  attacks.erase(
      std::remove_if(attacks.begin(), attacks.end(),
                     [&](const Attack& a) { return a.getID() == atk.getID(); }),
      attacks.end());
}

void MoveSet::rmDef(const Defend& def) {
  defenses.erase(
      std::remove_if(defenses.begin(), defenses.end(),
                     [&](const Defend& d) { return d.getID() == def.getID(); }),
      defenses.end());
}

const std::vector<Attack>& MoveSet::getAttacks() const { return this->attacks; }
void MoveSet::setAttacks(const std::vector<Attack>& attacks) {
  this->attacks = attacks;
}
const std::vector<Defend>& MoveSet::getDefenses() const {
  return this->defenses;
}
void MoveSet::setDefenses(const std::vector<Defend>& defenses) {
  this->defenses = defenses;
}
