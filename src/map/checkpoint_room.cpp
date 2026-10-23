#include "save/save_manager.h"
#include <map/checkpoint_room.h>

void CheckPointRoom::restore(Player& player) {
  player.heal(player.getBaseStatus().getHP());
  player.restoreMP(player.getBaseStatus().getMP());
}

void CheckPointRoom::onEnter(Game& game) {
  // TODO: checkpoint entry (no auto-save, saving happens on interact)
}

void CheckPointRoom::onInteract(Game& game) {
  // TODO: open slot picker (SaveManager::listSlots), then save(game, slot)
}

bool CheckPointRoom::save(const Game& game, unsigned int slot) {
  // TODO: trigger a save (only allowed in checkpoints, FR-20)
  // needs a SaveManager reachable from here, then saveGame(slot, game)
  return false;
}
