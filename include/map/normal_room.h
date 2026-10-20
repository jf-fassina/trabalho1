#ifndef _ROOM_NORMAL_H
#define _ROOM_NORMAL_H

#include <character/npc.h>
#include <map/unsafe_room.h>
#include <reused.h>

class NormalRoom : public UnsafeRoom {
private:
  std::vector<NPC> enemy_pool;

public:
  void onEnter(Game& game) override;
  std::vector<NPC> spawnEnemies() const;

  const std::vector<NPC> &getEnemyPool() const;
  void setEnemyPool(const std::vector<NPC> &enemy_pool);
};
#endif
