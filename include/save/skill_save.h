// DONE:
#ifndef _SKILL_SAVE_H
#define _SKILL_SAVE_H

#include <reused.h>
#include <save/status_table_save.h>

class SkillSave {
public:
  std::string name, desc;
  StatusTableSave status;
};
#endif
