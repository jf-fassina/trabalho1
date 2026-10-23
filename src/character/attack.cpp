#include <character/attack.h>
#include <character/character.h>

unsigned int Attack::getCurrentID() { return current_id++; }
unsigned int Attack::getID() const { return this->id_atk; }

Attack::Attack() : dmg(0), mp_cost(0), id_atk(getCurrentID()), name("") {}
Attack::Attack(const std::string& nm, unsigned int dmg, unsigned int mp)
    : dmg(dmg), mp_cost(mp), id_atk(getCurrentID()), name(nm) {}

unsigned int Attack::getDmg() const { return this->dmg; }
void Attack::setDmg(unsigned int dmg) { this->dmg = dmg; }
unsigned int Attack::getMpCost() const { return this->mp_cost; }
void Attack::setMpCost(unsigned int mp_cost) { this->mp_cost = mp_cost; }
const std::string& Attack::getName() const { return this->name; }
void Attack::setName(const std::string& name) { this->name = name; }
