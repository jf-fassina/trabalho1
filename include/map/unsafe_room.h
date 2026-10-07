#ifndef _ROOM_UNSAFE_H
#define _ROOM_UNSAFE_H

class UnsafeRoom{
  private:
    virtual float encounterRate;
  public:
    virtual bool rollEncounter();
    virtual void onEnter(Game game);
}
#endif
