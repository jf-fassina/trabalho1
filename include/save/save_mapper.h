// DONE:
#ifndef _SAVE_MAPPER_H
#define _SAVE_MAPPER_H

#include <character/npc.h>
#include <character/player.h>
#include <game/game.h>
#include <game/loader.h>
#include <game/progress.h>
#include <map/game_map.h>
#include <reused.h>
#include <save/map_save.h>
#include <save/npc_save.h>
#include <save/player_save.h>
#include <save/progress_save.h>
#include <save/save_data.h>

class SaveMapper {
private:
  Loader loader;

public:
  SaveData toSaveData(const Game& game);
  Game toGame(const SaveData& data);
  PlayerSave toPlayerSave(const Player& player);
  Player fromPlayerSave(const PlayerSave& save);
  MapSave toMapSave(const GameMap& map);
  GameMap fromMapSave(const MapSave& save);
  NPCSave toNPCSave(const NPC& npc);
  NPC fromNPCSave(const NPCSave& save);
  ProgressSave toProgressSave(const Progress& progress);
  Progress fromProgressSave(const ProgressSave& save);
};
#endif
