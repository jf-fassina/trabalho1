// WIP: onEnter
#include <map/boss_room.h>

void BossRoom::onEnter(Game& game) {
  // TODO: boss entry (start the boss battle if not defeated)
  // if (!defeated) game.startBattle({boss});
  // The win (setDefeated(true), Progress event) is handled in
  // Game::endBattle. Loader also puts the boss in GameMap's NPC list:
  // fight one copy only, keep both in sync or drop one.
}

const NPC& BossRoom::getBoss() const { return this->boss; }
void BossRoom::setBoss(const NPC& boss) { this->boss = boss; }
bool BossRoom::isDefeated() const { return this->defeated; }
void BossRoom::setDefeated(bool defeated) { this->defeated = defeated; }
