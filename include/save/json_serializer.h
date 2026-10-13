#ifndef _SERIALIZER_JSON_H
#define _SERIALIZER_JSON_H

class JsonSerializer {
public:
  virtual void serialize(SaveData data, std::string path) = 0;
  virtual SaveData deserialize(std::string path) = 0;
};
#endif
