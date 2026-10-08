#ifndef _MULTIPLIER_H
#define _MULTIPLIER_H

class Multiplier {
private:
  float hp;
  float mp;
  float atk;
  float def;
  float spa;
  float spd;
  float spe;
  float lck;

public:
  StatusTable apply(StatusTable status_table);
};
#endif
