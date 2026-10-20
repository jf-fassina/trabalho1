#ifndef _TILE_H
#define _TILE_H

#include <reused.h>

class Tile {
private:
  uint8_t id_tile;
  bool walkable;
  std::string sprite;

public:

  uint8_t getId() const;
  void setId(uint8_t id_tile);
  const std::string &getSprite() const;
  void setSprite(const std::string &sprite);
  bool isWalkable() const;
  void setWalkable(bool walkable);
};
#endif
