#ifndef _ROOM_NORMAL_H
#define _ROOM_NORMAL_H

class NormalRoom {
private:
  std::vector<NPC> enemy_pool;

public:
  std::vector<NPC> spawnEnemies();
};
#endif
