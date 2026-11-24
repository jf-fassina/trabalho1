// REFAC: getArea returns a copy
#include <map/layout.h>

Area Layout::getArea(unsigned int id_area) const {
  for (const Area& a : this->areas) {
    if (a.getId() == id_area)
      return a;
  }
  throw std::out_of_range("Layout::getArea: area id not found");
}

const std::vector<Area>& Layout::getAreas() const { return this->areas; }
void Layout::setAreas(const std::vector<Area>& areas) { this->areas = areas; }
