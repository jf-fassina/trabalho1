#ifndef _ROOM_UNSAFE_H
#define _ROOM_UNSAFE_H

#include <map/room_type.h>

// Abstract
class UnsafeRoom : public RoomType {
protected:
  float encounter_rate;

public:
  virtual bool rollEncounter();
  void onEnter(Game& game) override = 0;
};
#endif
