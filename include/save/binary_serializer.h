// DONE:
#ifndef _SERIALIZER_BINARY_H
#define _SERIALIZER_BINARY_H

#include <save/serializer.h>

class BinarySerializer : public Serializer {
public:
  void serialize(const SaveData& data, const std::string& path) const override;
  SaveData deserialize(const std::string& path) const override;
  std::string extension() const override;
};
#endif
