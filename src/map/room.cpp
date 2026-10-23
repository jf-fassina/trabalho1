#include <game/game.h>
#include <map/room.h>

const Tile& Room::getTile(unsigned int x, unsigned int y) const {
  // TODO: return tiles[y * width + x] (bounds checked)
}

void Room::enter(Game& game) {
  // TODO: delegate to type.onEnter(game)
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
const std::shared_ptr<RoomType>& Room::getType() const { return this->type; }
void Room::setType(const std::shared_ptr<RoomType>& type) { this->type = type; }
