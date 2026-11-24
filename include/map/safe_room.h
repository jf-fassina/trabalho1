// DONE:
#ifndef _ROOM_SAFE_H
#define _ROOM_SAFE_H

#include <map/room_type.h>

// Abstract
class SafeRoom : public RoomType {
public:
  void onEnter(Game& game) override = 0;
};

#endif
