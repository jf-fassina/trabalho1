#ifndef _PLAYER_SAVE_H
#define _PLAYER_SAVE_H

#include <reused.h>
#include <save/bag_save.h>
#include <save/moveset_save.h>
#include <save/position_save.h>
#include <save/status_table_save.h>

class PlayerSave {
public:
  std::string name;
  bool sex;
  unsigned int id_race;
  unsigned int id_class;
  unsigned int lvl;
  unsigned int xp;
  unsigned int hp;
  unsigned int mp;
  StatusTableSave base_status;
  BagSave bag;
  std::vector<unsigned int> id_skills;
  MoveSetSave moves;
  PositionSave position;
};
#endif
