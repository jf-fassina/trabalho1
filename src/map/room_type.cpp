// DONE:
#include <game/game.h>
#include <map/room_type.h>

const std::string& RoomType::getName() const { return this->name; }
void RoomType::setName(const std::string& name) { this->name = name; }
