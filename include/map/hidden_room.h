// DONE:
#ifndef _ROOM_HIDDEN_H
#define _ROOM_HIDDEN_H

#include <map/unsafe_room.h>

class HiddenRoom : public UnsafeRoom {
private:
  bool discovered;

public:
  void onEnter(Game& game) override;
  void reveal();

  bool isDiscovered() const;
};
#endif
