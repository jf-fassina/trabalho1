#ifndef _AREA_H
#define _AREA_H

class Area {
private:
  unsigned int id_area;
  std::string name;
  unsigned int toughness;
  std::vector<Room> rooms;

public:
  std::vector<Room> getRooms();
};
#endif
