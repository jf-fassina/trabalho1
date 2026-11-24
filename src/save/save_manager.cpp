// DONE:
#include <filesystem>
#include <save/save_manager.h>

namespace fs = std::filesystem;

SaveManager::SaveManager(const std::string& directory,
                         std::shared_ptr<Serializer> serializer)
    : directory(directory), serializer(std::move(serializer)) {}

std::string SaveManager::slotPath(unsigned int slot) const {
  return (fs::path(directory) /
          ("slot_" + std::to_string(slot) + serializer->extension()))
      .string();
}

bool SaveManager::saveGame(unsigned int slot, const Game& game) {
  try {
    fs::create_directories(directory);
    SaveData data = save_mapper.toSaveData(game);
    data.slot_name = "slot_" + std::to_string(slot);
    // write to a temp file first so a failed write never corrupts a good save
    std::string path = slotPath(slot);
    std::string tmp = path + ".tmp";
    serializer->serialize(data, tmp);
    fs::rename(tmp, path);
    return true;
  } catch (const std::exception& e) {
    std::cerr << "saveGame failed: " << e.what() << '\n';
    return false;
  }
}

Game SaveManager::loadGame(unsigned int slot) {
  if (!existsSave(slot))
    throw std::runtime_error("loadGame: no save in slot " +
                             std::to_string(slot));
  return save_mapper.toGame(serializer->deserialize(slotPath(slot)));
}

std::vector<SlotInfo> SaveManager::listSlots() const {
  std::vector<SlotInfo> slots;
  if (!fs::is_directory(directory))
    return slots;
  const std::string prefix = "slot_";
  const std::string ext = serializer->extension();
  for (const auto& entry : fs::directory_iterator(directory)) {
    const std::string name = entry.path().filename().string();
    if (name.size() <= prefix.size() + ext.size() ||
        name.compare(0, prefix.size(), prefix) != 0 ||
        name.compare(name.size() - ext.size(), ext.size(), ext) != 0)
      continue;
    try {
      std::string id_str = name.substr(
          prefix.size(), name.size() - prefix.size() - ext.size());
      SaveData data = serializer->deserialize(entry.path().string());
      SlotInfo info;
      info.id_slot = static_cast<unsigned int>(std::stoul(id_str));
      info.path = entry.path().string();
      info.timestamp = data.timestamp;
      info.player_name = data.player.name;
      info.lvl = data.player.lvl;
      info.current_map = static_cast<unsigned int>(
          std::stoul(data.player.position.id_map));
      slots.push_back(info);
    } catch (const std::exception&) {
      // unreadable or foreign file: skip it
    }
  }
  std::sort(slots.begin(), slots.end(),
            [](const SlotInfo& a, const SlotInfo& b) {
              return a.id_slot < b.id_slot;
            });
  return slots;
}

bool SaveManager::deleteSlot(unsigned int slot) {
  std::error_code ec;
  return fs::remove(slotPath(slot), ec);
}

bool SaveManager::existsSave(unsigned int slot) const {
  std::error_code ec;
  return fs::is_regular_file(slotPath(slot), ec);
}
