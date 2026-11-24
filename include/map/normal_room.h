// DONE:
#ifndef _ROOM_NORMAL_H
#define _ROOM_NORMAL_H

#include <character/npc.h>
#include <map/unsafe_room.h>
#include <reused.h>

class NormalRoom : public UnsafeRoom {
private:
  // each entry: enemy group + spawn weight
  std::vector<std::pair<std::vector<NPC>, unsigned int>> enemy_pool;

public:
  void onEnter(Game& game) override;
  std::vector<NPC> spawnEnemies() const;

  using EnemyPool = std::vector<std::pair<std::vector<NPC>, unsigned int>>;
  const EnemyPool& getEnemyPool() const;
  void setEnemyPool(const EnemyPool& enemy_pool);
};
#endif
