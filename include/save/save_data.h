#ifndef _SAVE_DATA_H
#define _SAVE_DATA_H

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
