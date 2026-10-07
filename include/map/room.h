#ifndef _ROOM_H
#define _ROOM_H

class Room {
private:
  unsigned int id_room;
  std::string name;
  unsigned int width;
  unsigned int height;
  std::vector<Tile> tiles;
  RoomType type;

public:
  Tile getTile(unsigned int x, unsigned int y);
  void enter(Game game);
}
