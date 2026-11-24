// DONE:
#ifndef _SAVE_MANAGER_H
#define _SAVE_MANAGER_H

#include <game/game.h>
#include <reused.h>
#include <save/save_mapper.h>
#include <save/serializer.h>
#include <save/slot_info.h>

class SaveManager {
private:
  std::string directory;
  std::shared_ptr<Serializer> serializer; // Json or Binary
  SaveMapper save_mapper;

  std::string slotPath(unsigned int slot) const;

public:
  SaveManager(const std::string& directory,
              std::shared_ptr<Serializer> serializer);
  bool saveGame(unsigned int slot, const Game& game);
  Game loadGame(unsigned int slot);
  std::vector<SlotInfo> listSlots() const;
  bool deleteSlot(unsigned int slot);
  bool existsSave(unsigned int slot) const;
};
#endif
