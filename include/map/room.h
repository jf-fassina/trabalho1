#ifndef _ROOM_H
#define _ROOM_H

#include <map/room_type.h>
#include <map/tile.h>
#include <reused.h>

class Game; // see room_type.h

class Room {
private:
  unsigned int id_room;
  std::string name;
  unsigned int width;
  unsigned int height;
  std::vector<Tile> tiles;
  std::shared_ptr<RoomType> type; // polymorphic: SafeRoom / UnsafeRoom family

public:
  Tile getTile(unsigned int x, unsigned int y);
  void enter(Game& game);
};
#endif
