#ifndef _TILE_H
#define _TILE_H

#include <reused.h>

class Tile {
private:
  uint8_t id_tile;
  bool walkable;
  std::string sprite;

public:
  bool isWalkable();
};
#endif
