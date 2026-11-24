// WIP: onEnter
#include <map/hidden_room.h>

void HiddenRoom::onEnter(Game& game) {
  // TODO: hidden room entry (reveal on discovery)
  // 1. if (!discovered) reveal();
  // 2. store it in Progress (e.g. event "hidden_<map>_<room>") so a save
  //    keeps the room found; reveal() alone is lost when the map reloads.
  // 3. it is an unsafe room: roll for a fight like the others, e.g.
  //    if (rollEncounter()) game.startBattle(...).
}

void HiddenRoom::reveal() { this->discovered = true; }
bool HiddenRoom::isDiscovered() const { return this->discovered; }
