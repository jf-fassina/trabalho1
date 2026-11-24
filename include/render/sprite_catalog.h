// DONE:
#ifndef _SPRITE_CATALOG_H
#define _SPRITE_CATALOG_H

#include <character/npc.h>
#include <item/item.h>

// Which sprite (path relative to assets/) draws each game object.
class SpriteCatalog {
public:
  static constexpr const char* PLAYER = "sprites/gaucho.png";
  static constexpr const char* EQUIP_SHEET = "sprites/items/equip_sheet.png";
  static constexpr const char* ICONS = "sprites/ui/icons_16.png";
  static constexpr int CELL = 32; // equip_sheet.png cell size
  static constexpr int ICON = 16; // icons_16.png cell size

  static const char* npc(NPCType type);
  // the NPC's sprite, or the player's for anything else
  static const char* character(const Character& character);
  // equip_sheet.png: column = item kind, row = tier (rarity)
  static int equipColumn(EquipSlot slot);
  static int equipRow(Rarity rarity);
};
#endif
