#ifndef _MULTIPLIER_H
#define _MULTIPLIER_H

#include <character/status_table.h>

class Multiplier {
private:
  float hp, mp, atk, def, spa, spd, spe, lck;

public:
  StatusTable apply(StatusTable status_table);
};
#endif
