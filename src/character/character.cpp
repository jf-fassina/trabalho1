#include <character/character.h>

void Character::calculateStatus() {
  status = char_class.applyMult(race.applyMult(base_status));
}

void Character::takeDmg(unsigned int amount) {
  unsigned int hp = status.getHP();
  status.setHP(amount >= hp ? 0 : hp - amount);
};

void Character::heal(unsigned int amount) {
  status.setHP(status.getHP() + amount);
};

Character::Character() {
  this->name = "unnamed";
  this->sex = true;
  this->race = Race();
  this->char_class = CharClass();
  this->base_status = StatusTable();
  this->moves = MoveSet();
  this->calculateStatus();
};

Character::~Character() {
  // TODO: destructor
};

const std::string &Character::getName() const { return this->name; }
void Character::setName(const std::string &name) { this->name = name; }
bool Character::isSex() const { return this->sex; }
void Character::setSex(bool sex) { this->sex = sex; }
const Race &Character::getRace() const { return this->race; }
void Character::setRace(const Race &race) { this->race = race; }
const CharClass &Character::getCharClass() const { return this->char_class; }
void Character::setCharClass(const CharClass &char_class) { this->char_class = char_class; }
const StatusTable &Character::getBaseStatus() const { return this->base_status; }
void Character::setBaseStatus(const StatusTable &base_status) { this->base_status = base_status; }
const StatusTable &Character::getStatus() const { return this->status; }
void Character::setStatus(const StatusTable &status) { this->status = status; }
const MoveSet &Character::getMoves() const { return this->moves; }
void Character::setMoves(const MoveSet &moves) { this->moves = moves; }
