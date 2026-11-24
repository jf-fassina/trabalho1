// DONE:
#ifndef _TILE_H
#define _TILE_H

#include <map/tile_id.h>
#include <reused.h>

// How a tile blocks movement. OBJECT: decided by the composite object that
// owns the tile (see assets/data/objects.json), e.g. a door's state.
enum class TileCollision { NONE, SOLID, OBJECT, HAZARD };

// One entry of the tile registry (assets/data/tiles.json).
class Tile {
private:
  TileId id_tile;
  bool walkable, interactable;
  std::string name, sprite;
  std::string layer;  // void, floor, wall, segment, overlay, entity
  std::string object; // owning composite object, "" for none
  TileCollision collision;

public:
  // overlay tiles are drawn over the room's base floor
  bool isOverlay() const;

  TileId getId() const;
  void setId(TileId id_tile);
  const std::string &getName() const;
  void setName(const std::string &name);
  const std::string &getSprite() const;
  void setSprite(const std::string &sprite);
  const std::string &getLayer() const;
  void setLayer(const std::string &layer);
  const std::string &getObject() const;
  void setObject(const std::string &object);
  TileCollision getCollision() const;
  void setCollision(TileCollision collision);
  bool isWalkable() const;
  void setWalkable(bool walkable);
  bool isInteractable() const;
  void setInteractable(bool interactable);
};
#endif
