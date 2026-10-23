#include "character/multiplier.h"
#include <character/player.h>

int Player::getRequiredXP() const {
  int magic_mult = 220;
  // o numero eu tirei de revelaçoes feitas pelo demogorgon
  // apos rasgar o veu da realidade e adentrar o plano transcendental

  //                          k      *   lvl     *       ln(lvl + 1);
  return static_cast<int>(magic_mult * this->lvl * std::log(this->lvl + 1.0));
}

Player::Player() : lvl(1), xp(0), gold(0) {}

void Player::gainXP(unsigned int amount) {
  this->xp += amount;
  lvlUp();
}

bool Player::equip(const Item& item) {
  EquipSlot slot = item.getEquipSlot();

  if ((slot & (RIGHT_HAND | LEFT_HAND)) == (RIGHT_HAND | LEFT_HAND)) {
    // TODO: both hands
  } else if (slot & RIGHT_HAND) {
    // TODO: right hand
  } else if (slot & LEFT_HAND) {
    // TODO: left hand
  } else if (slot & HELMET) {
    // TODO: helmet
  } else if (slot & CHESTPLATE) {
    // TODO: chestplate
  } else if (slot & LEGGINGS) {
    // TODO: leggings
  } else if (slot & BOOTS) {
    // TODO: boots
  } else if (slot & ACCESSORY) {
    // TODO: accessory
  } else if (slot & BAG) {
    // TODO: bag
  }
  return false;
}

void Player::lvlUp() {
  int required;
  while ((required = this->getRequiredXP()) > 0 &&
         this->xp >= static_cast<unsigned int>(required)) {
    this->xp -= required;
    this->lvl++;
  }

  // f(lvl) = 2^(lvl/14.2) / 6.7 + lvl
  // isso da 120,2 vezes de bonus no nivel 100
  // comportamento quase linear em ate aprox nivel 70
  // acho q vale pq o grind e bem grande
  // ( precisa de 4mi de xp para chegar ao lvl 100 hhehheheheheh )
  // vai ser fd balancear...

  this->base_status.applyMult(
      Multiplier(std::pow(2, this->lvl / 14.2) / 6.7 + this->lvl));
  // aqui mexe direto nos status base, ou seja recalcula tdo eu acredito
  // pleo menos es a intencao
}

const Bag& Player::getBag() const { return this->bag; }
void Player::setBag(const Bag& bag) { this->bag = bag; }
const SkillSet& Player::getSkills() const { return this->skills; }
void Player::setSkills(const SkillSet& skills) { this->skills = skills; }
unsigned int Player::getLvl() const { return this->lvl; }
void Player::setLvl(unsigned int lvl) { this->lvl = lvl; }
unsigned int Player::getXp() const { return this->xp; }
void Player::setXp(unsigned int xp) { this->xp = xp; }
unsigned int Player::getGold() const { return this->gold; }
void Player::setGold(unsigned int gold) { this->gold = gold; }
const Position& Player::getPos() const { return this->pos; }
void Player::setPos(const Position& pos) { this->pos = pos; }
