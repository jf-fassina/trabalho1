// DONE:
#ifndef _SERIALIZER_H
#define _SERIALIZER_H

#include <reused.h>
#include <save/save_data.h>

// Interface
class Serializer {
public:
  virtual ~Serializer() = default;
  virtual void serialize(const SaveData& data, const std::string& path) const = 0;
  virtual SaveData deserialize(const std::string& path) const = 0;
  virtual std::string extension() const = 0; // ".json" or ".sav"
};
#endif
