// WIP: events and variables are not stored
#include <game/progress.h>
// MAJOR: PROGRESS cpp
void Progress::setEvent(const std::string& key, bool value) {
  // TODO: events[key] = value
  // this->events[key] = value;
}

bool Progress::hasEvent(const std::string& key) const {
  // TODO: look up key in events
  // auto it = events.find(key);
  // return it != events.end() && it->second;
  return false;
}

void Progress::setVariable(const std::string& key, int value) {
  // TODO: variables[key] = value
  // this->variables[key] = value;
}

// header too. Also progress.h needs <map> (reused.h does not include it).
int Progress::getVariable(const std::string& key) const {
  // TODO: look up key in variables
  // auto it = variables.find(key);
  // return it == variables.end() ? 0 : it->second;
  return 0;
}

const std::map<std::string, bool>& Progress::getEvents() const {
  return this->events;
}
const std::map<std::string, int>& Progress::getVariables() const {
  return this->variables;
}
