// DONE:
#ifndef _ROOM_H
#define _ROOM_H

#include <map/map_object.h>
#include <map/room_type.h>
#include <map/tile.h>
#include <reused.h>

class Game; // see room_type.h

class Room {
private:
  unsigned int id_room, width, height;
  std::string name, category; // category: CHECKPOINT, CORRIDOR, NORMAL, ...
  std::vector<Tile> tiles;    // row-major, width * height
  Tile base_floor;            // drawn under overlay tiles (props)
  std::vector<MapObject> objects;
  std::shared_ptr<RoomType> type; // polymorphic: SafeRoom / UnsafeRoom family

public:
  const Tile& getTile(unsigned int x, unsigned int y) const;
  void enter(Game& game);

  unsigned int getId() const;
  void setId(unsigned int id_room);
  unsigned int getWidth() const;
  void setWidth(unsigned int width);
  unsigned int getHeight() const;
  void setHeight(unsigned int height);
  const std::string &getName() const;
  void setName(const std::string &name);
  const std::vector<Tile> &getTiles() const;
  void setTiles(const std::vector<Tile> &tiles);
  const std::string &getCategory() const;
  void setCategory(const std::string &category);
  const Tile &getBaseFloor() const;
  void setBaseFloor(const Tile &base_floor);
  const std::vector<MapObject> &getObjects() const;
  void setObjects(const std::vector<MapObject> &objects);
  const std::shared_ptr<RoomType> &getType() const;
  void setType(const std::shared_ptr<RoomType> &type);
};
#endif
