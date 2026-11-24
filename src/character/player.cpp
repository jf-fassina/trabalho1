// WIP: equip
#include "character/multiplier.h"
#include <character/player.h>

unsigned int Player::getRequiredXP() const {
  // deveria estar definido em outro lugar mas chefe is chefe ne pae
  const int magic_mult = 220;
  // INFO: o numero eu tirei de revelaçoes feitas pelo demogorgon
  // apos rasgar o veu da realidade e adentrar o plano transcendental

  //                          k      *   lvl     *       ln(lvl + 1);
  return static_cast<unsigned int>(magic_mult * this->lvl *
                                   std::log1p(this->lvl));
}

Player::Player() : lvl(1), xp(0), gold(0) {}

void Player::gainXP(unsigned int amount) {
  this->xp += amount;
  if (this->xp >= getRequiredXP())
    lvlUp();
}

bool Player::equip(const Item& item) {
  EquipSlot slot = item.getEquipSlot();
  // CRITICAL: Equip
  if ((slot & (RIGHT_HAND | LEFT_HAND)) == (RIGHT_HAND | LEFT_HAND)) {
    // TODO: both hands
    // Two-handed weapon: unequip what is in RIGHT_HAND and in LEFT_HAND
    // (bag.getEquipped(slot) -> setEquipped(false)), then equip this one.
    // Every branch below ends the same way: copy the bag,
    // findItemStack(item)->setEquipped(true), setBag, calculateStatus(),
    // return true. Item not in the bag -> return false.
  } else if (slot & RIGHT_HAND) {
    // TODO: right hand
    // Unequip the current RIGHT_HAND item, and a two-handed weapon if one
    // is held; then equip this one.
  } else if (slot & LEFT_HAND) {
    // TODO: left hand
    // Unequip the current LEFT_HAND item, and a two-handed weapon if one
    // is held; then equip this one.
  } else if (slot & HELMET) {
    // TODO: helmet
    // Unequip the current HELMET, equip this one.
  } else if (slot & CHESTPLATE) {
    // TODO: chestplate
    // Unequip the current CHESTPLATE, equip this one.
  } else if (slot & LEGGINGS) {
    // TODO: leggings
    // Unequip the current LEGGINGS, equip this one.
  } else if (slot & BOOTS) {
    // TODO: boots
    // Unequip the current BOOTS, equip this one.
  } else if (slot & ACCESSORY) {
    // TODO: accessory
    // Unequip the current ACCESSORY, equip this one.
  } else if (slot & BAG) {
    // TODO: bag
    // BAG items are consumables, not gear: cannot be equipped, return
    // false (they go through Game::useItem / Item::use).
  }
  return false;
}

// f(lvl) = 2^(lvl/14.2) / 6.7 + lvl
// isso da 120,2 vezes de bonus no nivel 100
// comportamento quase linear em ate aprox nivel 70
// acho q vale pq o grind e bem grande
// ( precisa de 4mi de xp para chegar ao lvl 100 hhehheheheheh )
// vai ser fd balancear...
float Player::growth(unsigned int lvl) {
  return static_cast<float>(std::pow(2, lvl / 14.2) / 6.7 + lvl);
}

void Player::lvlUp() {
  const unsigned int old_lvl = this->lvl;
  unsigned int required;
  while ((required = this->getRequiredXP()) > 0 && this->xp >= required) {
    this->xp -= required;
    this->lvl++;
  }
  if (this->lvl == old_lvl)
    return; // no level gained: stats stay as they are

  // Stats at a level are (level 1 stats) * f(lvl). Multiplying by f(lvl)
  // again on every level up would stack the old bonuses (f(10) ~ 10x per
  // call), so scale by f(new) / f(old) only: the product of these ratios
  // is f(lvl) / f(1). Both tables scale, so the current HP/MP keep their
  // fraction of the maximum.
  const Multiplier step(growth(this->lvl) / growth(old_lvl));
  this->base_status.applyMult(step);
  this->status.applyMult(step);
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
