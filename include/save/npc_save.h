#ifndef _NPC_SAVE_H
#define _NPC_SAVE_H

#include <reused.h>
#include <save/position_save.h>
#include <save/status_table_save.h>

class NPCSave {
public:
  unsigned int id_npc;
  std::string type;
  PositionSave position;
  StatusTableSave baseStatus;
  bool alive;
  unsigned int id_loot_table;
};
#endif
