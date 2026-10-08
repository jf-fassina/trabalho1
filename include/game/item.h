#ifndef _ITEM_H
#define _ITEM_H

enum Rarity { COMMON, UNCOMMON, RARE, EPIC, LEGENDARY };
// talvez trocar por um uint_8
//  0 -> bag slot?
//  1 -→ accessory
//  1 -> boots
//  1 -→ leggings
//  1 -> chestplate
//  1 -→ helmet
//  1 -> left hand
//  1 -→ right hand
/*
 *enum EquipSlot{
 *  NONE,
 *  LEFT_HAND,
 *  RIGHT_HAND,
 *  BOTH_HANDS,
 *  HELMET,
 *  CHESTPLATE,
 *  LEGGINGS,
 *  BOOTS,
 *  ACCESSORY
 *};
 */
class Item {
private:
  unsigned int id_item;
  std::string name;
  std::string desc;
  StatusTable status;
  unsigned int price;
  Rarity rarity;
  uint8_t equip_slot;
};

#endif
