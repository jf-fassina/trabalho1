#ifndef _SERIALIZER_H
#define _SERIALIZER_H

#include <reused.h>
#include <save/save_data.h>

// Interface
class Serializer {
public:
  virtual ~Serializer() = default;
  virtual void serialize(SaveData data, std::string path) = 0;
  virtual SaveData deserialize(std::string path) = 0;
};
#endif
