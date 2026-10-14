#ifndef _SLOT_INFO_H
#define _SLOT_INFO_H

class SlotInfo {
private:
  unsigned int id;
  std::string path;
  std::string timestamp;
  std::string player_name;
  unsigned int current_map;
  unsigned int lvl;
};
#endif
