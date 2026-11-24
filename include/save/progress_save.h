// DONE:
#ifndef _PROGRESS_SAVE_H
#define _PROGRESS_SAVE_H

#include <reused.h>

class ProgressSave {
public:
  std::map<std::string, bool> events;
  std::map<std::string, int> variables;
};
#endif
