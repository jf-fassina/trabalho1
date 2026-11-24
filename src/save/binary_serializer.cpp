// REFAC: outdated NOTE
#include <cereal/archives/binary.hpp>
#include <save/binary_serializer.h>
#include <save/save_archive.h>

// NOTE: same remark as json_serializer.cpp about `= 0` in the header.
void BinarySerializer::serialize(const SaveData& data,
                                 const std::string& path) const {
  std::ofstream out(path, std::ios::binary);
  if (!out)
    throw std::runtime_error("BinarySerializer: cannot open " + path);
  cereal::BinaryOutputArchive ar(out);
  ar(data);
}

SaveData BinarySerializer::deserialize(const std::string& path) const {
  std::ifstream in(path, std::ios::binary);
  if (!in)
    throw std::runtime_error("BinarySerializer: cannot open " + path);
  SaveData data{};
  cereal::BinaryInputArchive ar(in);
  ar(data);
  return data;
}

std::string BinarySerializer::extension() const { return ".sav"; }
