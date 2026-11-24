// DONE:
#ifndef _NPC_H
#define _NPC_H

#include <character/character.h>
#include <character/player.h>
#include <character/position.h>
#include <item/loot_table.h>
#include <reused.h>

enum NPCType { FRIENDLY, MERCHANT, ENEMY, BOSS };

class Game; // npc.h is included by game.h

class NPC : public Character {
private:
  unsigned int id_npc, xp_reward, lvl;
  NPCType type;
  bool interactable, alive;
  LootTable loot_table;
  Position position;
  std::vector<std::string> dialogue; // one page per string

public:
  void interact(Game& game);

  unsigned int getIdNpc() const;
  unsigned int getXpReward() const;
  unsigned int getLvl() const;
  NPCType getType() const;
  bool isInteractable() const;
  bool isAlive() const;
  const LootTable &getLootTable() const;
  const Position &getPosition() const;
  const std::vector<std::string> &getDialogue() const;
  void setIdNpc(unsigned int id_npc);
  void setXpReward(unsigned int xp_reward);
  void setLvl(unsigned int lvl);
  void setType(NPCType type);
  void setInteractable(bool interactable);
  void setAlive(bool alive);
  void setLootTable(const LootTable &loot_table);
  void setPosition(const Position &position);
  void setDialogue(const std::vector<std::string> &dialogue);
};
#endif
