#ifndef _SERIALIZER_BINARY_H
#define _SERIALIZER_BINARY_H
class BinarySerializer {
public:
  virtual void serialize(SaveData data, std::string path) = 0;
  virtual SaveData deserialize(std::string path) = 0;
};
#endif
