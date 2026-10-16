#ifndef _STATUS_TABLE_H
#define _STATUS_TABLE_H

class Character;

class StatusTable {
private:
  float hp, mp, atk, def, spa, spd, spe, lck;
  friend class Character;

public:
  StatusTable();//default base status
  StatusTable(float hp, float mp, float atk, float def, float spa, float spd,
              float spe, float lck);
  StatusTable sum(StatusTable& status_table);
};
#endif
