#ifndef _STATUS_TABLE_H
#define _STATUS_TABLE_H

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
  StatusTable sum(StatusTable status_table);
};
#endif
