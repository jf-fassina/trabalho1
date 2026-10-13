#ifndef _NPC_SAVE_H
#define _NPC_SAVE_H

class NPCSave {
  unsigned int id_npc;
  std::string type;
  PositionSave position;
  StatusTableSave baseStatus;
  bool alive;
  unsigned int id_loot_table;
};
#endif
