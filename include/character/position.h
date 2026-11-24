// DONE:
#ifndef _POSITION_H
#define _POSITION_H

class Position {
private:
  float x = 0, y = 0;
  unsigned int id_map = 0;
  unsigned int id_room = 0; // room inside the map (Room::getId)

public:
  float getX() const;
  void setX(float x);
  float getY() const;
  void setY(float y);
  unsigned int getIdMap() const;
  void setIdMap(unsigned int id_map);
  unsigned int getIdRoom() const;
  void setIdRoom(unsigned int id_room);
};
#endif
