#ifndef _ROOM_TYPE_H
#define _ROOM_TYPE_H

class RoomType {
private:
  virtual std::string name;

public:
  virtual void onEnter(Game game);
};

#endif
