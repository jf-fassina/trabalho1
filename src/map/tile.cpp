// DONE:
#include <map/tile.h>

bool Tile::isOverlay() const { return this->layer == "overlay"; }
TileId Tile::getId() const { return this->id_tile; }
void Tile::setId(TileId id_tile) { this->id_tile = id_tile; }
const std::string& Tile::getName() const { return this->name; }
void Tile::setName(const std::string& name) { this->name = name; }
const std::string& Tile::getSprite() const { return this->sprite; }
void Tile::setSprite(const std::string& sprite) { this->sprite = sprite; }
const std::string& Tile::getLayer() const { return this->layer; }
void Tile::setLayer(const std::string& layer) { this->layer = layer; }
const std::string& Tile::getObject() const { return this->object; }
void Tile::setObject(const std::string& object) { this->object = object; }
TileCollision Tile::getCollision() const { return this->collision; }
void Tile::setCollision(TileCollision collision) {
  this->collision = collision;
}
bool Tile::isWalkable() const { return this->walkable; }
void Tile::setWalkable(bool walkable) { this->walkable = walkable; }
bool Tile::isInteractable() const { return this->interactable; }
void Tile::setInteractable(bool interactable) {
  this->interactable = interactable;
}
