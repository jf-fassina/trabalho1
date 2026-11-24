// DONE:
#ifndef _ROOM_UNSAFE_H
#define _ROOM_UNSAFE_H

#include <map/room_type.h>

// Abstract
class UnsafeRoom : public RoomType {
protected:
  float encounter_rate;

public:
  virtual bool rollEncounter() const;
  void onEnter(Game& game) override = 0;

  float getEncounterRate() const;
  void setEncounterRate(float encounter_rate);
};
#endif
