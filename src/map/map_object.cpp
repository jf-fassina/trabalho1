// DONE:
#include <map/map_object.h>

bool MapObject::isLink() const { return this->target_room >= 0; }

const std::string& MapObject::getId() const { return this->id; }
void MapObject::setId(const std::string& id) { this->id = id; }
const std::string& MapObject::getDef() const { return this->def; }
void MapObject::setDef(const std::string& def) { this->def = def; }
const std::string& MapObject::getState() const { return this->state; }
void MapObject::setState(const std::string& state) { this->state = state; }
const std::string& MapObject::getFacing() const { return this->facing; }
void MapObject::setFacing(const std::string& facing) { this->facing = facing; }
unsigned int MapObject::getX() const { return this->x; }
void MapObject::setX(unsigned int x) { this->x = x; }
unsigned int MapObject::getY() const { return this->y; }
void MapObject::setY(unsigned int y) { this->y = y; }
int MapObject::getTargetMap() const { return this->target_map; }
void MapObject::setTargetMap(int target_map) { this->target_map = target_map; }
int MapObject::getTargetRoom() const { return this->target_room; }
void MapObject::setTargetRoom(int target_room) {
  this->target_room = target_room;
}
const std::string& MapObject::getTargetDoor() const {
  return this->target_door;
}
void MapObject::setTargetDoor(const std::string& target_door) {
  this->target_door = target_door;
}
const std::vector<unsigned int>& MapObject::getLoot() const {
  return this->loot;
}
void MapObject::setLoot(const std::vector<unsigned int>& loot) {
  this->loot = loot;
}
