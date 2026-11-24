// DONE:
#ifndef _PROGRESS_H
#define _PROGRESS_H

#include <map>
#include <reused.h>

class Progress {
private:
  std::map<std::string, bool> events;
  std::map<std::string, int> variables;

public:
  void setEvent(const std::string& key, bool value);
  bool hasEvent(const std::string& key) const;
  void setVariable(const std::string& key, int value);
  int getVariable(const std::string& key) const;

  const std::map<std::string, bool>& getEvents() const;
  const std::map<std::string, int>& getVariables() const;
};

#endif
