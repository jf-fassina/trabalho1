// DONE:
#ifndef _ROOM_BOSS_H
#define _ROOM_BOSS_H

#include <character/npc.h>
#include <map/unsafe_room.h>

class BossRoom : public UnsafeRoom {
private:
  NPC boss;
  bool defeated;

public:
  void onEnter(Game& game) override;
  const NPC &getBoss() const;
  void setBoss(const NPC &boss);
  bool isDefeated() const;
  void setDefeated(bool defeated);
};
#endif
