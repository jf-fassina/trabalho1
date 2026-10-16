#ifndef _NPC_H
#define _NPC_H

#include <character/character.h>
#include <character/player.h>
#include <character/position.h>
#include <item/loot_table.h>
#include <reused.h>

enum NPCType { FRIENDLY, MERCHANT, ENEMY, BOSS };

class NPC : public Character {
private:
  unsigned int id_npc, xp_reward, lvl;
  NPCType type;
  bool interactable, alive;
  LootTable loot_table;
  Position position;

public:
  void interact(Player player);
};
#endif
