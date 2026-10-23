#include <map/tile.h>

uint8_t Tile::getId() const { return this->id_tile; }
void Tile::setId(uint8_t id_tile) { this->id_tile = id_tile; }
const std::string& Tile::getSprite() const { return this->sprite; }
void Tile::setSprite(const std::string& sprite) { this->sprite = sprite; }
bool Tile::isWalkable() const { return this->walkable; }
void Tile::setWalkable(bool walkable) { this->walkable = walkable; }
