// WIP: save needs a SaveManager
#ifndef _ROOM_CHECKPOINT_H
#define _ROOM_CHECKPOINT_H

#include <character/player.h>
#include <map/safe_room.h>

class CheckPointRoom : public SafeRoom {
public:
  void onEnter(Game& game) override;
  void onInteract(Game& game) override;
  void restore(Player& player);
  bool save(const Game& game, unsigned int slot);
};
#endif
