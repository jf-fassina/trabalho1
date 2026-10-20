#include <character/position.h>

float Position::getX() const { return this->x; }
void Position::setX(float x) { this->x = x; }
float Position::getY() const { return this->y; }
void Position::setY(float y) { this->y = y; }
unsigned int Position::getIdMap() const { return this->id_map; }
void Position::setIdMap(unsigned int id_map) { this->id_map = id_map; }
