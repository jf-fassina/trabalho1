#ifndef _SAVE_DATA_H
#define _SAVE_DATA_H

#include <reused.h>
#include <save/map_save.h>
#include <save/player_save.h>
#include <save/progress_save.h>

class SaveData {
public:
  int version;
  std::string timestamp;
  std::string slot_name;
  PlayerSave player;
  std::vector<MapSave> map;
  ProgressSave progress;
};
#endif
