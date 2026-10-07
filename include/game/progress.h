#ifndef _PROGRESS_H
#define _PROGRESS_H

#include <reused.h>


class Progress{
  private:
    std::map<std::string, bool> events;
    std::map<std::string, int> variables;
  public:
    void setEvent(std::string key, bool value);
    bool hasEvent(std::string key);
    void setVariable(std::string key, int value);
    int getVariable(std::String key);
};

#endif
