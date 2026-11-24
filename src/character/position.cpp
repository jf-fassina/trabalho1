// DONE:
#include <character/position.h>

float Position::getX() const { return this->x; }
void Position::setX(float x) { this->x = x; }
float Position::getY() const { return this->y; }
void Position::setY(float y) { this->y = y; }
unsigned int Position::getIdMap() const { return this->id_map; }
void Position::setIdMap(unsigned int id_map) { this->id_map = id_map; }
unsigned int Position::getIdRoom() const { return this->id_room; }
void Position::setIdRoom(unsigned int id_room) { this->id_room = id_room; }
