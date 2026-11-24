// DONE:
#ifndef _DIALOGUE_H
#define _DIALOGUE_H

#include <character/npc.h>
#include <reused.h>

// A conversation with an NPC, read one page at a time.
class Dialogue {
private:
  std::string speaker;
  NPCType type = FRIENDLY; // picks the portrait
  std::vector<std::string> pages;
  size_t page = 0;

public:
  Dialogue() = default;
  Dialogue(const std::string& speaker, NPCType type,
           const std::vector<std::string>& pages);

  bool isEmpty() const;
  bool hasMore() const; // a page after the current one
  bool next();          // go to the next page; false after the last one

  const std::string& getSpeaker() const;
  NPCType getType() const;
  const std::string& getPage() const; // current page
};
#endif
