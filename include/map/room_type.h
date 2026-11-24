// DONE:
#ifndef _ROOM_TYPE_H
#define _ROOM_TYPE_H

#include <reused.h>

// Game includes GameMap -> Layout -> Area -> Room -> RoomType: only forward
// declare it here. The .cpp files include <game/game.h>.
class Game;

// Abstract
class RoomType {
protected:
  std::string name;

public:
  virtual ~RoomType() = default;
  virtual void onEnter(Game& game) = 0;
  virtual void onInteract(Game&) {} // default: nothing to interact with

  const std::string& getName() const;
  void setName(const std::string& name);
};

#endif
