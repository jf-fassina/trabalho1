#ifndef _ROOM_CHECKPOINT_H
#define _ROOM_CHECKPOINT_H

#include <character/player.h>
#include <map/safe_room.h>

class CheckPointRoom : public SafeRoom {
public:
  void onEnter(Game& game) override;
  void restore(Player& player);
  void save(const Player& player);
};
#endif
