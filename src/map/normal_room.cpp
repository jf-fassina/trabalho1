// WIP: spawnEnemies returns nothing
#include <game/game.h>
#include <map/normal_room.h>

std::vector<NPC> NormalRoom::spawnEnemies() const {
  // TODO: pick enemies from enemy_pool
  // Must return a value (now it falls off the end: undefined behaviour,
  // same crash as Room::getTile). Weighted pick:
  // 1. enemy_pool empty -> return {}.
  // 2. total = sum of weights; r = uniform 0..total-1 (Random::rng()).
  // 3. walk the pool, r -= weight; return the group where r < weight.
  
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
