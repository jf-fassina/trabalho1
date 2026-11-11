#include <game/game.h>
#include <map/room.h>

const Tile& Room::getTile(unsigned int x, unsigned int y) const {
  // TODO: return tiles[y * width + x] (bounds checked)
  // Bug: no return statement -> crash (SIGILL) when called.
  // if (x >= width || y >= height) throw std::out_of_range("tile");
  // return tiles[y * width + x];
}

void Room::enter(Game& game) {
  // TODO: delegate to type.onEnter(game)
  // if (type) type->onEnter(game);
  // Called by Game when the player steps through a door into this room.
}

unsigned int Room::getId() const { return this->id_room; }
void Room::setId(unsigned int id_room) { this->id_room = id_room; }
unsigned int Room::getWidth() const { return this->width; }
void Room::setWidth(unsigned int width) { this->width = width; }
unsigned int Room::getHeight() const { return this->height; }
void Room::setHeight(unsigned int height) { this->height = height; }
const std::string& Room::getName() const { return this->name; }
void Room::setName(const std::string& name) { this->name = name; }
const std::vector<Tile>& Room::getTiles() const { return this->tiles; }
void Room::setTiles(const std::vector<Tile>& tiles) { this->tiles = tiles; }
const std::string& Room::getCategory() const { return this->category; }
void Room::setCategory(const std::string& category) {
  this->category = category;
}
TileId Room::getBaseFloor() const { return this->base_floor; }
void Room::setBaseFloor(TileId base_floor) { this->base_floor = base_floor; }
const std::vector<MapObject>& Room::getObjects() const { return this->objects; }
void Room::setObjects(const std::vector<MapObject>& objects) {
  this->objects = objects;
}
const std::shared_ptr<RoomType>& Room::getType() const { return this->type; }
void Room::setType(const std::shared_ptr<RoomType>& type) { this->type = type; }
