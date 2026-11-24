// DONE:
#include <map/area.h>

const std::vector<Room>& Area::getRooms() const { return this->rooms; }
void Area::setRooms(const std::vector<Room>& rooms) { this->rooms = rooms; }
unsigned int Area::getId() const { return this->id_area; }
void Area::setId(unsigned int id_area) { this->id_area = id_area; }
unsigned int Area::getToughness() const { return this->toughness; }
void Area::setToughness(unsigned int toughness) { this->toughness = toughness; }
const std::string& Area::getName() const { return this->name; }
void Area::setName(const std::string& name) { this->name = name; }
