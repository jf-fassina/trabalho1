// DONE:
#include <render/sprite_catalog.h>

const char* SpriteCatalog::npc(NPCType type) {
  switch (type) {
  case MERCHANT:
    return "sprites/merchant.png";
  case ENEMY:
    return "sprites/slime.png";
  case BOSS:
    return "sprites/monster.png";
  case FRIENDLY:
    break;
  }
  return "sprites/npc.png";
}

const char* SpriteCatalog::character(const Character& character) {
  if (const NPC* npc = dynamic_cast<const NPC*>(&character))
    return SpriteCatalog::npc(npc->getType());
  return PLAYER;
}

int SpriteCatalog::equipColumn(EquipSlot slot) {
  switch (slot) {
  case HELMET:
    return 0;
  case CHESTPLATE:
    return 1;
  case LEGGINGS:
    return 2;
  case BOOTS:
    return 3;
  case RIGHT_HAND:
    return 4;
  case LEFT_HAND:
    return 6;
  case ACCESSORY:
    return 7;
  case BAG:
    break;
  }
  return 0;
}

int SpriteCatalog::equipRow(Rarity rarity) {
  return std::clamp(static_cast<int>(rarity), 0, 3);
}
