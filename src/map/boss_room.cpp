#include <map/boss_room.h>

const NPC& BossRoom::getBoss() const { return this->boss; }
void BossRoom::setBoss(const NPC& boss) { this->boss = boss; }
bool BossRoom::isDefeated() const { return this->defeated; }
void BossRoom::setDefeated(bool defeated) { this->defeated = defeated; }
