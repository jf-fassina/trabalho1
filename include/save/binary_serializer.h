#ifndef _SERIALIZER_BINARY_H
#define _SERIALIZER_BINARY_H

#include <save/serializer.h>

class BinarySerializer : public Serializer {
public:
  void serialize(SaveData data, std::string path) override;
  SaveData deserialize(std::string path) override;
};
#endif
