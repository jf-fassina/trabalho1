// REFAC: outdated NOTE
#include <cereal/archives/json.hpp>
#include <save/json_serializer.h>
#include <save/save_archive.h>

// NOTE: json_serializer.h declares these as pure virtual (`= 0`). A pure
// virtual may be defined, but JsonSerializer stays abstract until the header
// derives from Serializer and declares them `override` (without `= 0`).
void JsonSerializer::serialize(const SaveData& data,
                               const std::string& path) const {
  std::ofstream out(path);
  if (!out)
    throw std::runtime_error("JsonSerializer: cannot open " + path);
  cereal::JSONOutputArchive ar(out); // flushes on destruction
  ar(cereal::make_nvp("save", data));
}

SaveData JsonSerializer::deserialize(const std::string& path) const {
  std::ifstream in(path);
  if (!in)
    throw std::runtime_error("JsonSerializer: cannot open " + path);
  SaveData data{};
  cereal::JSONInputArchive ar(in);
  ar(cereal::make_nvp("save", data));
  return data;
}

std::string JsonSerializer::extension() const { return ".json"; }
