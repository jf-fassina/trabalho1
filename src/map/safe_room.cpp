// WIP: onEnter
#include <game/game.h>
#include <map/safe_room.h>

void SafeRoom::onEnter(Game& game) {
  // TODO: safe room entry (no encounters)
  // Never roll a fight here. Shared safe-room behaviour (none yet, maybe
  // a small heal) goes here; CheckPointRoom/ShopRoom override onEnter and
  // can call SafeRoom::onEnter(game) first.
}
