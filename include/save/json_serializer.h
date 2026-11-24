// DONE:
#ifndef _SERIALIZER_JSON_H
#define _SERIALIZER_JSON_H

#include <save/serializer.h>

class JsonSerializer : public Serializer {
public:
  void serialize(const SaveData& data, const std::string& path) const override;
  SaveData deserialize(const std::string& path) const override;
  std::string extension() const override;
};
#endif
