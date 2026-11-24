// DONE:
#include <character/character.h>
#include <character/multiplier.h>
#include <character/status_table.h>

StatusTable::StatusTable() {
  this->hp = 20;
  this->mp = 10;
  this->atk = 5;
  this->def = 5;
  this->spa = 5;
  this->spd = 5;
  this->spe = 10;
  this->lck = 1;
}

StatusTable::StatusTable(float hp, float mp, float atk, float def, float spa,
                         float spd, float spe, float lck) {
  this->hp  = static_cast<unsigned int>(hp);
  this->mp  = static_cast<unsigned int>(mp);
  this->atk = static_cast<unsigned int>(atk);
  this->def = static_cast<unsigned int>(def);
  this->spa = static_cast<unsigned int>(spa);
  this->spd = static_cast<unsigned int>(spd);
  this->spe = static_cast<unsigned int>(spe);
  this->lck = static_cast<unsigned int>(lck);
}

void StatusTable::applyMult(const Multiplier& mult) {
  this->hp  = static_cast<unsigned int>(std::lround(this->hp * mult.getHP()));
  this->mp  = static_cast<unsigned int>(std::lround(this->mp * mult.getMP()));
  this->atk = static_cast<unsigned int>(std::lround(this->atk * mult.getAtk()));
  this->def = static_cast<unsigned int>(std::lround(this->def * mult.getDef()));
  this->spa = static_cast<unsigned int>(std::lround(this->spa * mult.getSpA()));
  this->spd = static_cast<unsigned int>(std::lround(this->spd * mult.getSpD()));
  this->spe = static_cast<unsigned int>(std::lround(this->spe * mult.getSpe()));
  this->lck = static_cast<unsigned int>(std::lround(this->lck * mult.getLck()));
}

unsigned int StatusTable::getHP()   const { return this->hp; }
unsigned int StatusTable::getMP()   const { return this->mp; }
unsigned int StatusTable::getAtk()  const { return this->atk; }
unsigned int StatusTable::getDef()  const { return this->def; }
unsigned int StatusTable::getSpA()  const { return this->spa; }
unsigned int StatusTable::getSpD()  const { return this->spd; }
unsigned int StatusTable::getSpe()  const { return this->spe; }
unsigned int StatusTable::getLck()  const { return this->lck; }
void StatusTable::setHP(unsigned int hp)   { this->hp = hp; }
void StatusTable::setMP(unsigned int mp)   { this->mp = mp; }
void StatusTable::setAtk(unsigned int atk) { this->atk = atk; }
void StatusTable::setDef(unsigned int def) { this->def = def; }
void StatusTable::setSpA(unsigned int spa) { this->spa = spa; }
void StatusTable::setSpD(unsigned int spd) { this->spd = spd; }
void StatusTable::setSpe(unsigned int spe) { this->spe = spe; }
void StatusTable::setLck(unsigned int lck) { this->lck = lck; }
