// DONE:
#ifndef _MULTIPLIER_H
#define _MULTIPLIER_H

#include <character/status_table.h>

class Multiplier {
private:
  float hp, mp, atk, def, spa, spd, spe, lck;

public:
  Multiplier();
  Multiplier(float mt);
  Multiplier(float hp, float mp, float atk, float def, float spa, float spd,
             float spe, float lck);

  float getHP() const;
  float getMP() const;
  float getAtk() const;
  float getDef() const;
  float getSpA() const;
  float getSpD() const;
  float getSpe() const;
  float getLck() const;
};
#endif
