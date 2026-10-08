#ifndef _NPC_H
#define _NPC_H

enum NPCType { FRIENDLY, MERCHANT, ENEMY, BOSS };

class NPC {
private:
  unsigned int id_npc;
  NPCType type;
  bool interactable;
  bool alive;
  unsigned int xpReward;
  LootTable loot_table;
  Position position;

public:
  void interact(Player player);
};
#endif
