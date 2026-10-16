#ifndef _SERIALIZER_JSON_H
#define _SERIALIZER_JSON_H

#include <save/serializer.h>

class JsonSerializer : public Serializer {
public:
  void serialize(SaveData data, std::string path) override;
  SaveData deserialize(std::string path) override;
};
#endif
