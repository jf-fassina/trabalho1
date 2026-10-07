#ifndef _LAYOUT_H
#define _LAYOUT_H

class Layout {
private:
  std::vector<Area> areas;

public:
  Area getArea(unsigned int id_area);
};
#endif
