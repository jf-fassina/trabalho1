#ifndef _RACE_H
#define _RACE_H

class Race {
private:
  unsigned int id_race;
  std::string name;
  std::string desc;
  Multiplier mult;
  SkillSet skills;

public:
  StatusTable applyMult(StatusTable status_table);
};
#endif
