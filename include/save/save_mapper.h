#ifndef _SAVE_MAPPER_H
#define _SAVE_MAPPER_H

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
