#include <character/character.h>

void Character::calculateStatus() {
  status = char_class.applyMult(race.applyMult(base_status));
}

void Character::takeDmg(unsigned int amount) {
  unsigned int hp = status.getHP();
  status.setHP(amount >= hp ? 0 : hp - amount);
};

void Character::heal(unsigned int amount) {
  unsigned int hp_atual = this->status.getHP(),
               hp_max = this->base_status.getHP();
  status.setHP(amount + hp_atual > hp_max ? hp_max : hp_atual + amount);
};

bool Character::spendMP(unsigned int amount) {
  if (unsigned int mp_atual = this->status.getMP(); mp_atual - amount >= 0) {
    status.setMP(mp_atual >= amount);
    return true;
  }

  // TODO:throw unsuficient MP exception
  // Bug first: mp_atual - amount is unsigned, so it is never < 0; the check
  // always passes and MP wraps around. Compare mp_atual >= amount instead.
  // Then, when MP is short: throw NotEnoughMp (exception/rpg_exception.h)
  // instead of returning false, or keep the bool and let the caller throw.
  // Pick one; Battle::executeAtk/executeDef must match it.
  return false;
}

void Character::restoreMP(unsigned int amount) {
  unsigned int mp_at = this->status.getMP(), mp_mx = this->base_status.getMP();
  status.setMP(amount + mp_at >= mp_mx ? mp_mx : mp_at + amount);
}

Character::Character() {
  this->name = "unnamed";
  this->sex = true;
  this->race = Race();
  this->char_class = CharClass();
  this->base_status = StatusTable();
  this->moves = MoveSet();
  this->calculateStatus();
};

const std::string& Character::getName() const { return this->name; }
void Character::setName(const std::string& name) { this->name = name; }
bool Character::isSex() const { return this->sex; }
void Character::setSex(bool sex) { this->sex = sex; }
const Race& Character::getRace() const { return this->race; }
void Character::setRace(const Race& race) { this->race = race; }
const CharClass& Character::getCharClass() const { return this->char_class; }
void Character::setCharClass(const CharClass& char_class) {
  this->char_class = char_class;
}
const StatusTable& Character::getBaseStatus() const {
  return this->base_status;
}
void Character::setBaseStatus(const StatusTable& base_status) {
  this->base_status = base_status;
}
const StatusTable& Character::getStatus() const { return this->status; }
void Character::setStatus(const StatusTable& status) { this->status = status; }
const MoveSet& Character::getMoves() const { return this->moves; }
void Character::setMoves(const MoveSet& moves) { this->moves = moves; }

Character::~Character() = default;
