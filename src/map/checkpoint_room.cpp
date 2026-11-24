// WIP: onEnter, onInteract, save
#include "save/save_manager.h"
#include <map/checkpoint_room.h>

void CheckPointRoom::restore(Player& player) {
  player.heal(player.getBaseStatus().getHP());
  player.restoreMP(player.getBaseStatus().getMP());
}

void CheckPointRoom::onEnter(Game& game) {
  // TODO: checkpoint entry (no auto-save, saving happens on interact)
  // Nothing to save here. Remember this room as the respawn point
  // (Progress variables "checkpoint_map" / "checkpoint_room") so
  // Game::endBattle can send a dead player back here.
}

void CheckPointRoom::onInteract(Game& game) {
  // TODO: open slot picker (SaveManager::listSlots), then save(game, slot)
  // 1. heal: Player p = game.getPlayer(); restore(p); game.setPlayer(p);
  //    (getPlayer() is const, so copy, change, set back).
  // 2. Game cannot push screens: set a "save requested" state/flag in Game
  //    that ExploreScreen reads, and let it push a slot picker screen
  //    listing SaveManager::listSlots().
  // 3. when a slot is picked: save(game, slot).
}

bool CheckPointRoom::save(const Game& game, unsigned int slot) {
  // TODO: trigger a save (only allowed in checkpoints, FR-20)
  // needs a SaveManager reachable from here, then saveGame(slot, game)
  // Get a SaveManager here: pass SaveManager& as a parameter, or keep a
  // SaveManager* in CheckPointRoom set when the room is built. Then
  // return save_manager.saveGame(slot, game);
  return false;
}
