#ifndef _POSITION_H
#define _POSITION_H

class Position {
private:
  float x = 0, y = 0;
  unsigned int id_map = 0;

public:
  float getX() const;
  void setX(float x);
  float getY() const;
  void setY(float y);
  unsigned int getIdMap() const;
  void setIdMap(unsigned int id_map);
};
#endif
