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

/*
JSON
- nlohmann/json: header-only, API simples, to_json/from_json por tipo. Melhor
opção para json_serializer.cpp.
- RapidJSON: mais rápido, API mais verbosa.

Binário
- cereal: header-only, C++11. Mesma função serialize() gera JSON, XML ou
binário. Cobre json_serializer.cpp e binary_serializer.cpp com uma lib só.
- msgpack-c: binário compacto, parecido com JSON.
- FlatBuffers / protobuf: precisam de schema e gerador de código. Exagero para
save de RPG.
- Boost.Serialization: funciona, mas é pesada.

Recomendação: nlohmann/json para JSON, e cereal ou std::fstream manual para
binário. Se o trabalho da disciplina exigir serialização própria, evite as libs.

Instalação no Arch: sudo pacman -S nlohmann-json cereal.
*/
