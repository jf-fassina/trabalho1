#include <game/game.h>
#include <map/normal_room.h>

std::vector<NPC> NormalRoom::spawnEnemies() const {
  // TODO: pick enemies from enemy_pool
  
}

void NormalRoom::onEnter(Game& game) {
  if (rollEncounter())
    game.startBattle(spawnEnemies());
}

const NormalRoom::EnemyPool& NormalRoom::getEnemyPool() const {
  return this->enemy_pool;
}
void NormalRoom::setEnemyPool(const EnemyPool& enemy_pool) {
  this->enemy_pool = enemy_pool;
}
