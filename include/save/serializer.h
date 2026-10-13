#ifndef _SERIALIZER_H
#define _SERIALIZER_H

class Serializer {
public:
  virtual void serialize(SaveData data, std::string path) = 0;
  virtual SaveData deserialize(std::string path) = 0;
};
#endif
