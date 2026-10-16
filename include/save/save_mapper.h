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
  SaveData toSaveData(Game game);
  Game toGame(SaveData data);
  PlayerSave toPlayerSave(Player player);
  Player fromPlayerSave(PlayerSave save);
  MapSave toMapSave(GameMap map);
  GameMap fromMapSave(MapSave save);
  NPCSave toNPCSave(NPC npc);
  NPC fromNPCSave(NPCSave save);
  ProgressSave toProgressSave(Progress progress);
  Progress fromProgressSave(ProgressSave save);
};
#endif
