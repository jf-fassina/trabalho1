#include <game/progress.h>

void Progress::setEvent(const std::string& key, bool value) {
  // TODO: events[key] = value
}

bool Progress::hasEvent(const std::string& key) const {
  // TODO: look up key in events
  return false;
}

void Progress::setVariable(const std::string& key, int value) {
  // TODO: variables[key] = value
}

// NOTE: progress.h declares this with `std::String` (typo, should be
// `std::string`); the definition below uses the correct type, so fix the
// header too. Also progress.h needs <map> (reused.h does not include it).
int Progress::getVariable(const std::string& key) const {
  // TODO: look up key in variables
  return 0;
}

const std::map<std::string, bool> &Progress::getEvents() const { return this->events; }
const std::map<std::string, int> &Progress::getVariables() const { return this->variables; }
