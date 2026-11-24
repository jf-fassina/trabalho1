// REFAC: getArea returns a copy
#ifndef _LAYOUT_H
#define _LAYOUT_H

#include <map/area.h>
#include <reused.h>

class Layout {
private:
  std::vector<Area> areas;

public:
  Area getArea(unsigned int id_area) const;

  const std::vector<Area> &getAreas() const;
  void setAreas(const std::vector<Area> &areas);
};
#endif
