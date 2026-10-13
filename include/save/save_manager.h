#ifndef _SAVE_MANAGER_H
#define _SAVE_MANAGER_H

class SaveManager {
private:
  std::string directory;
  Serializer serializer;
  SaveMapper save_mapper;

public:
  bool saveGame(unsigned int slot, Game game);
  Game loadGame(unsigned int slot);
  std::vector<SlotInfo> listSlots();
  bool deleteSlot(unsigned int slot);
  bool existsSave(unsigned int slot);
};
#endif
